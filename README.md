# Image Processing Engine (`namespace JN`)

> **Status: Work in Progress**

Lightweight C++20 image processing library and CLI tool built from scratch with a focus on memory safety, clean OOP/generic design, and systems-level performance.

## Currently Implemented
- `JN::ImageBuffer` — flat contiguous 1D 8-bit image buffer with bounds-checked pixel access (`at(x, y, channel)`).
- Binary Netpbm I/O — reading and writing **PPM (P6)** and **PGM (P5)** with header comment handling and strict validation.
- Point filters — additive **Brightness** (with saturation via `std::clamp`) and **Greyscale** (Rec. 601 luminance).

## Roadmap
- [x] Binary PPM P6 / PGM P5 I/O & basic point filters
- [ ] OOP filter hierarchy (`Filter` → `PointFilter` → concrete filters) & `FilterPipeline`
- [ ] 2D convolution filters (Gaussian Blur, Sobel edge detection)
- [ ] Templated `ImageBuffer<T>` (`uint8_t`, `uint16_t`, `float`) + GoogleTest regression suite
- [ ] Custom RAII buffer, cache-line aligned `rowPitch`, profiling
- [ ] CLI interface & Doxygen documentation

## Build
Requires CMake 3.20+ and a C++20 compiler (AddressSanitizer & UndefinedBehaviorSanitizer enabled by default):

```bash
cmake -B build
cmake --build build
```
