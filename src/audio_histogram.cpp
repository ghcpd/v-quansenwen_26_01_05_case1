#include "audio_histogram.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

AudioHistogram::AudioHistogram(std::size_t buckets, std::uint16_t maxMagnitude)
    : m_counts(buckets, 0), m_maxMagnitude(maxMagnitude) {
    if (buckets == 0) {
        throw std::invalid_argument("buckets must be > 0");
    }
}

void AudioHistogram::addSample(std::int16_t sample) {
    const std::size_t bucket = bucketFor(sample);
    m_counts.at(bucket) += 1;
}

void AudioHistogram::addSamples(const std::vector<std::int16_t>& samples) {
    for (auto s : samples) {
        addSample(s);
    }
}

std::size_t AudioHistogram::bucketFor(std::int16_t sample) const {
    // Compute magnitude in a wider unsigned type to safely handle
    // std::numeric_limits<std::int16_t>::min() (which has magnitude 32768).
    const std::size_t magnitude = (sample == std::numeric_limits<std::int16_t>::min())
        ? static_cast<std::size_t>(m_maxMagnitude)
        : static_cast<std::size_t>(std::abs(static_cast<int>(sample)));

    const std::size_t bucketWidth = std::max<std::size_t>(
        1, static_cast<std::size_t>(m_maxMagnitude / m_counts.size()));

    std::size_t bucket = magnitude / bucketWidth;

    // Clamp to last bucket to avoid returning an out-of-range index when
    // magnitude == maxMagnitude.
    if (bucket >= m_counts.size()) bucket = m_counts.size() - 1;

    return bucket;
}
