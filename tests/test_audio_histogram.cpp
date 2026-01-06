#include "audio_histogram.h"

#include "doctest/doctest.h"

#include <cstdint>
#include <fstream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>

static std::vector<std::int16_t> readSamplesFile(const std::string& path) {
    std::ifstream in(path);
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
    const int mag = (s == std::numeric_limits<std::int16_t>::min()) ? 32768 : std::abs(s);
    const std::size_t bucketWidth = std::max<std::size_t>(1, static_cast<std::size_t>(maxMagnitude / buckets));
    const std::size_t bucket = static_cast<std::size_t>(mag) / bucketWidth;
    // Clamp to last bucket so expectations match implementation for extreme magnitudes.
    return (bucket >= buckets) ? (buckets - 1) : bucket;
}

TEST_CASE("AudioHistogram: INT16_MIN should not throw") {
    AudioHistogram hist(64);
    const auto minSample = std::numeric_limits<std::int16_t>::min();

    CHECK_NOTHROW(hist.addSample(minSample));
}

TEST_CASE("AudioHistogram: file-driven load with INT16_MIN should not throw and should increment expected bucket") {
    AudioHistogram hist(64);
    const auto samples = readSamplesFile("data/pcm_samples.txt");
    const std::size_t expected = expectedBucketSafe(std::numeric_limits<std::int16_t>::min(), hist.buckets());

    REQUIRE_NOTHROW(hist.addSamples(samples));

    const auto counts = hist.counts();

    // Build expected counts from the input file using the same bucketing helper.
    std::vector<std::size_t> expectedCounts(hist.buckets(), 0);
    for (auto s : samples) {
        expectedCounts[expectedBucketSafe(s, hist.buckets())]++;
    }

    // Sanity: total samples should match
    CHECK_EQ(std::accumulate(counts.begin(), counts.end(), static_cast<std::size_t>(0)), samples.size());

    // Compare per-bucket counts so test failure shows the mismatch location.
    CHECK(counts == expectedCounts);
}


int main() {
    doctest::Context ctx;
    return ctx.run();
}
