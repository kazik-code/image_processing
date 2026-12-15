# Image Processing Engine (`namespace JN`)

> **Status: Work in Progress** — currently working on 2D convolution filters.

Lightweight C++20 image processing library and interactive CLI tool built from scratch with a focus on memory safety, clean OOP/generic design, and systems-level performance.

## Currently Implemented
- **`JN::ImageBuffer`** — flat contiguous 1D 8-bit image buffer (1–4 channels, up to `1920x1080`) with bounds-checked pixel access (`at(x, y, channel)`).
- **Binary Netpbm I/O** — reading and writing **PPM (P6)** with header comment handling and strict validation.
- **Filter Hierarchy (`Filter.hpp`)** — abstract `Filter` base class (parameter metadata, validation, clamping) and `PointFilter` Template Method iterating pixel-by-pixel via `std::span`.
- **Point Filters (`PointFilters.hpp`)** — `BrightnessFilter`, `GreyScaleFilter`, `InvertFilter`, `ThresholdFilter`, `ContrastFilter`, `SepiaFilter`, and `PosterizeFilter`.
- **Interactive Pipeline (`JN::FilterPipeline`)** — CLI loop for chaining filters, configuring parameters, saving output after each step, and reverting changes (`r` to undo, `q` to quit).

## Roadmap
- [x] Binary PPM (P6) I/O & basic point filters
- [x] OOP filter hierarchy (`Filter` → `PointFilter` → concrete filters) & `FilterPipeline`
- [ ] **In progress:** 2D convolution filters (Gaussian Blur, Sobel edge detection)
- [ ] Templated `ImageBuffer<T>` (`uint8_t`, `uint16_t`, `float`) + GoogleTest regression suite
- [ ] Custom RAII buffer, cache-line aligned `rowPitch`, profiling
- [ ] Doxygen documentation

## Build
Requires CMake 3.20+ and a C++20 compiler (AddressSanitizer & UndefinedBehaviorSanitizer enabled by default):

```bash
cmake -B build
cmake --build build
cd build && ./image_processing
```

To disable sanitizers for release/benchmarking:

```bash
cmake -B build -DENABLE_SANITIZERS=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
