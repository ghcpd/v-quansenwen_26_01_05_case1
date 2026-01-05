# runtime-error-0105

A small, near-real-world C++ module that builds an amplitude histogram from 16-bit PCM audio samples.

This repo intentionally contains a **reproducible runtime issue**:
certain extreme input values can cause a **runtime `std::out_of_range` exception** while building the histogram.

## Project structure

```
.
├─ CMakeLists.txt
├─ src/
│  ├─ audio_histogram.h
│  ├─ audio_histogram.cpp
│  └─ main.cpp
├─ tests/
│  ├─ CMakeLists.txt
│  └─ test_audio_histogram.cpp
├─ third_party/
│  └─ doctest/
│     └─ doctest.h
└─ data/
   └─ pcm_samples.txt
```

## Build + run tests (single command)

From the repo root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build --config Debug && ctest --test-dir build -C Debug --output-on-failure
```

Expected: with the latest fixes applied the full test-suite passes (no runtime exceptions). Use the same command above to verify on your machine.

## Fix summary

- Behavior: the histogram now accepts the full int16 range (including -32768) without throwing and maps magnitudes equal to the configured maximum to the final bucket.
- Verification: the repository's unit tests exercise the extreme-value cases and should report 100% pass on a clean build.

## What this demonstrates

- A realistic data-processing module (audio amplitude histogram)
- A simple but non-trivial runtime failure scenario
- Clear failing tests that reproduce the issue

See `KNOWN_ISSUE.md` for details.
