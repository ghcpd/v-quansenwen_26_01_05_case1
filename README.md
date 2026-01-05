# runtime-error-0105

A small, near-real-world C++ module that builds an amplitude histogram from 16-bit PCM audio samples.

This repo previously contained a **reproducible runtime issue** where certain extreme input values caused a **runtime `std::out_of_range` exception** while building the histogram. The issue has been fixed.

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

Expected: tests now **pass** (100% tests passed).

## Fix Summary

- **Behavior**: Histogram building now handles all valid 16-bit PCM samples without throwing exceptions.
- **Changes**: Updated absolute value calculation to use `int` type and clamped bucket indices to prevent out-of-bounds access.

See `KNOWN_ISSUE.md` for historical details.
