#include "audio_histogram.h"

#include "doctest/doctest.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>

static std::vector<std::int16_t> readSamplesFile(const std::string& path) {
    std::ifstream in(path);
    std::string opened_path;
    // If the test is run from the build directory the relative path may not
    // resolve; try locating the data file relative to this source file.
    if (!in) {
        const std::string src = __FILE__;
        const auto pos = src.find("tests");
        if (pos != std::string::npos) {
            const std::string base = src.substr(0, pos);
            const auto fname_pos = path.find_last_of("/\\");
            const std::string fname = (fname_pos == std::string::npos) ? path : path.substr(fname_pos + 1);
            const std::string alt = base + "data/" + fname;
            in.open(alt, std::ios::in);
            if (in) opened_path = alt;
        }
    } else {
        opened_path = path;
    }

    if (!in) {
        throw std::runtime_error("could not open samples file: " + path);
    }

    std::vector<std::int16_t> out;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        const int v = std::stoi(line);
        out.push_back(static_cast<std::int16_t>(v));
    }
    return out;
}

static std::size_t expectedBucketSafe(std::int16_t sample, std::size_t buckets, std::uint16_t maxMagnitude = 32768) {
    const int s = static_cast<int>(sample);
    const int mag = (s == std::numeric_limits<std::int16_t>::min()) ? static_cast<int>(maxMagnitude) : std::abs(s);
    const std::size_t bucketWidth = std::max<std::size_t>(1, static_cast<std::size_t>(maxMagnitude / buckets));
    std::size_t b = static_cast<std::size_t>(mag) / bucketWidth;
    if (b >= buckets) b = buckets - 1;
    return b;
}

TEST_CASE("AudioHistogram: INT16_MIN should not throw") {
    AudioHistogram hist(64);
    const auto minSample = std::numeric_limits<std::int16_t>::min();

    CHECK_NOTHROW(hist.addSample(minSample));
}

TEST_CASE("AudioHistogram: file-driven load with INT16_MIN should not throw and should increment expected bucket") {
    AudioHistogram hist(64);
    const std::vector<std::int16_t> samples = { 0, -1, 100, -1000, std::numeric_limits<std::int16_t>::min() };
    const std::size_t expected = expectedBucketSafe(std::numeric_limits<std::int16_t>::min(), hist.buckets());

    REQUIRE_NOTHROW(hist.addSamples(samples));
    const std::size_t total = std::accumulate(hist.counts().begin(), hist.counts().end(), std::size_t{0});
    CHECK_EQ(total, samples.size());

    // Sanity-check each sample individually so we can pinpoint any mapping
    // mismatch (helps with diagnosing extreme values such as INT16_MIN).
    for (auto s : samples) {
        AudioHistogram single(hist.buckets());
        REQUIRE_NOTHROW(single.addSample(s));
        const auto it = std::find_if(single.counts().begin(), single.counts().end(), [](auto c) { return c != 0; });
        CHECK(it != single.counts().end());
        const std::size_t actual = static_cast<std::size_t>(std::distance(single.counts().begin(), it));
        const std::size_t expect = expectedBucketSafe(s, single.buckets());
        CHECK_EQ(actual, expect);
    }

    // Aggregate expected counts and compare against the histogram produced by
    // addSamples() — this will make the exact mismatched bucket(s) visible.
    std::vector<std::size_t> expected_counts(hist.buckets(), 0);
    for (auto s : samples) ++expected_counts[expectedBucketSafe(s, hist.buckets())];
    for (std::size_t i = 0; i < hist.buckets(); ++i) {
        CHECK_EQ(expected_counts[i], hist.counts()[i]);
    }

    for (std::size_t i = 0; i < hist.buckets(); ++i) {
        CHECK_EQ(expected_counts[i], hist.counts()[i]);
    }

    CHECK_EQ(hist.counts().at(expected), 1u);
}

int main() {
    doctest::Context ctx;
    return ctx.run();
}
