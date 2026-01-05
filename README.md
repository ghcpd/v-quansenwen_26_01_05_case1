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

Expected: tests pass. A previous runtime issue involving extreme int16 inputs (e.g. -32768) has been fixed — the histogram now handles those values without throwing and maps the maximum magnitude to the final bucket.

Fix summary: safe magnitude calculation for INT16_MIN and clamping of bucket indices to avoid out-of-range access.

## What this demonstrates

- A realistic data-processing module (audio amplitude histogram)
- A simple but non-trivial runtime failure scenario
- Clear failing tests that reproduce the issue

See `KNOWN_ISSUE.md` for details.
