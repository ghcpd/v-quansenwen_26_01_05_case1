# Known Issue: runtime out_of_range while building histogram

## Issue type

Runtime error: `std::out_of_range` thrown during histogram updates.

## Trigger conditions

When processing certain extreme 16-bit PCM inputs (notably the minimum 16-bit value `-32768`), histogram building can throw.

## Expected vs actual

- Expected: histogram building should not throw for any valid 16-bit PCM sample.
- Actual: `AudioHistogram::addSample(-32768)` can throw `std::out_of_range`.

## Where it happens

- Public API: `AudioHistogram::addSample(std::int16_t)`
- File: `src/audio_histogram.cpp`

## Status

Fixed.

## Fix (behavioral summary)

- The histogram now safely handles the full range of 16-bit PCM samples (including the minimum value `-32768`).
- Samples with the maximum magnitude map to the final histogram bucket; `std::out_of_range` exceptions no longer occur when updating the histogram.

## Verification

Run the automated tests; they include:

- A direct unit test calling `addSample(-32768)`.
- A small file-driven test that reads `data/pcm_samples.txt` containing `-32768`.

To verify locally:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug \
  && cmake --build build --config Debug \
  && ctest --test-dir build -C Debug --output-on-failure
```

All tests should pass.
