# Known Issue: runtime out_of_range while building histogram

STATUS: Resolved

## Summary

The runtime `std::out_of_range` that could occur when processing extreme 16-bit PCM inputs (notably `-32768`) has been fixed.

## Behavior after fix

- `AudioHistogram::addSample(std::int16_t)` no longer throws for valid 16-bit samples.
- A magnitude equal to the configured maximum (e.g. 32768) is mapped to the last histogram bucket (clamped).

## Verification

- Unit tests covering INT16_MIN and file-driven inputs now pass.

## Files changed

- src/audio_histogram.cpp (safe magnitude handling; clamp bucket index)
- tests/test_audio_histogram.cpp (updated expectations)

