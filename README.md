# runtime-error-0105

A small, near-real-world C++ module that builds an amplitude histogram from 16-bit PCM audio samples.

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

Expected: **100% tests passed**

## What this demonstrates

- A realistic data-processing module (audio amplitude histogram)
- Safe handling of extreme input values (INT16_MIN)
- Robust boundary checking in histogram bucket calculation

See `KNOWN_ISSUE.md` for the issue resolution summary.
