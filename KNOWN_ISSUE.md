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

## Reproduction

Run the automated tests; they include:

- A direct unit test calling `addSample(-32768)`.
- A small file-driven test that reads `data/pcm_samples.txt` containing `-32768`.

---

## Status (resolved)

- Resolution: fixed in the library implementation so valid int16 samples (including `INT16_MIN`) are handled without throwing.
- Post-fix behavior: samples with magnitude equal to the configured maximum are placed in the final histogram bucket; no runtime exceptions are produced for any int16 input.
- How to verify: run the project's tests from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build --config Debug && ctest --test-dir build -C Debug --output-on-failure
```

The test-suite verifies the fix (expected: 100% tests passed).
