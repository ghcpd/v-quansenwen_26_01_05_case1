#include "audio_histogram.h"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    AudioHistogram hist(64);

    std::vector<std::int16_t> samples = {0, -1, 123, -1000, 2000};
    hist.addSamples(samples);

    std::cout << "Buckets: " << hist.buckets() << "\n";
    std::cout << "First bucket count: " << hist.counts().at(0) << "\n";

    return 0;
}
