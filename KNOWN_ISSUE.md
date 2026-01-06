# Known Issue: runtime out_of_range while building histogram (FIXED)

## Issue type

Runtime error: `std::out_of_range` thrown during histogram updates.

## Trigger conditions

When processing certain extreme 16-bit PCM inputs (notably the minimum 16-bit value `-32768`), histogram building could throw.

## Expected vs actual

- Expected: histogram building should not throw for any valid 16-bit PCM sample.
- Actual: Previously, `AudioHistogram::addSample(-32768)` could throw `std::out_of_range`.

## Where it happened

- Public API: `AudioHistogram::addSample(std::int16_t)`
- File: `src/audio_histogram.cpp`

## Reproduction

Run the automated tests; they include:

- A direct unit test calling `addSample(-32768)`.
- A small file-driven test that reads `data/pcm_samples.txt` containing `-32768`.

## Fix

- Updated `bucketFor` to use safe absolute value calculation and clamp bucket indices.
- Tests now pass without exceptions.
