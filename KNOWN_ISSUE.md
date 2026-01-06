# Issue Resolution: runtime out_of_range while building histogram

## Status

**RESOLVED** ✓

All tests pass. The histogram now safely handles all valid 16-bit PCM values without throwing exceptions.

## What was fixed

The `bucketFor()` method in `src/audio_histogram.cpp` now:

1. **Explicitly handles INT16_MIN**: `-32768` is treated as magnitude 32768, avoiding signed integer overflow in `std::abs()`
2. **Clamps bucket indices**: The calculated bucket index is clamped to the valid range `[0, m_counts.size() - 1]` to prevent out-of-bounds access

## Testing

Run the automated tests to verify:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build --config Debug && ctest --test-dir build -C Debug --output-on-failure
```

Expected result: **100% tests passed**
