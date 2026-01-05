#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

class AudioHistogram {
public:
    // buckets: number of histogram buckets.
    // maxMagnitude: maximum magnitude expected (e.g. 32768 for int16 PCM).
    explicit AudioHistogram(std::size_t buckets = 64, std::uint16_t maxMagnitude = 32768);

    void addSample(std::int16_t sample);
    void addSamples(const std::vector<std::int16_t>& samples);

    const std::vector<std::size_t>& counts() const noexcept { return m_counts; }
    std::size_t buckets() const noexcept { return m_counts.size(); }

private:
    std::size_t bucketFor(std::int16_t sample) const;

    std::vector<std::size_t> m_counts;
    std::uint16_t m_maxMagnitude;
};
