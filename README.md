# Image Processing Engine (`namespace JN`)

> **Status: Work in Progress** — next up: Otsu / adaptive thresholding.

Lightweight C++20 image processing library and interactive CLI tool built from scratch with a focus on memory safety, clean OOP/generic design, and systems-level performance.

## Currently Implemented
- **`JN::ImageBuffer`** — flat contiguous 1D 8-bit image buffer (1–4 channels, up to ~8.3 MP / `3840x2160` pixels regardless of orientation) with bounds-checked pixel access (`at(x, y, channel)`).
- **Binary Netpbm I/O** — reading and writing **PPM (P6)** / **PGM (P5)** with header comment handling and strict validation.
- **Filter Hierarchy (`Filter.hpp`)** — abstract `Filter` base class (parameter metadata, validation, clamping) and `PointFilter` Template Method iterating pixel-by-pixel via `std::span`.
- **Point Filters (`PointFilters.hpp`)** — `BrightnessFilter`, `GreyScaleFilter`, `InvertFilter`, `ThresholdFilter`, `ContrastFilter`, `SepiaFilter`, and `PosterizeFilter`.
- **Convolution Filters (`ConvolutionFilters.hpp`)** — `GaussianBlurFilter` (adjustable sigma) and `SobelFilter` (edge detection), built on a shared `ConvolutionFilter` base that repeats border pixels at the image edges.
- **Composable Pipeline (`JN::FilterPipeline`)** — Composite `Filter` chaining any sequence of filters into reusable presets (e.g. basic OCR preprocessing: `GreyScale` → global `Threshold`).
- **Interactive CLI (`JN::InteractiveCLI`)** — console loop for selecting filters or presets, configuring parameters, saving output after each step, and reverting changes (`r` to undo, `q` to quit).

---

## Visual Examples

### 1. Basic OCR Preprocessing (`GreyScale` → Global `Threshold`)

Comparison on a real smartphone photo of a book page with uneven lighting (bright top, shadowed bottom and spine):

<table>
  <tr>
    <td align="center" valign="top"><img src="images/readme/ocr_original.jpg" width="320" alt="Original photo" /></td>
    <td align="center" valign="top"><img src="images/readme/ocr_threshold_low.png" width="320" alt="Threshold 90" /></td>
  </tr>
  <tr>
    <td align="center" valign="top"><sub><b>Original</b></sub></td>
    <td align="center" valign="top"><sub><b>Threshold (90)</b><br />(shadow gone, top text thinned)</sub></td>
  </tr>
  <tr>
    <td align="center" valign="top"><img src="images/readme/ocr_threshold_mid.png" width="320" alt="Threshold 120" /></td>
    <td align="center" valign="top"><img src="images/readme/ocr_threshold_high.png" width="320" alt="Threshold 150" /></td>
  </tr>
  <tr>
    <td align="center" valign="top"><sub><b>Threshold (120)</b><br />(readable body, noisy heading &amp; bottom corner)</sub></td>
    <td align="center" valign="top"><sub><b>Threshold (150)</b><br />(crisp top, shadowed bottom lost)</sub></td>
  </tr>
</table>

> **Takeaway:** A single global threshold is **not yet optimal for real-world OCR** under uneven illumination. Lower thresholds clear shadows at the cost of washing out bright regions (especially the heading), while higher thresholds keep the top sharp but crush shadowed paragraphs and footnotes into black. Proper document preprocessing requires **Otsu** or **local adaptive thresholding** (tracked in the roadmap below).

---

### 2. Point Filters Showcase

<table>
  <tr>
    <td align="center"><img src="images/readme/rysy_original.jpg" width="190" alt="Original" /><br /><sub><b>Original</b></sub></td>
    <td align="center"><img src="images/readme/rysy_brightness.jpg" width="190" alt="Brightness (-50)" /><br /><sub><b>Brightness (-50)</b></sub></td>
    <td align="center"><img src="images/readme/rysy_greyscale.jpg" width="190" alt="GreyScale" /><br /><sub><b>GreyScale</b></sub></td>
    <td align="center"><img src="images/readme/rysy_invert.jpg" width="190" alt="Invert" /><br /><sub><b>Invert</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="images/readme/rysy_threshold.png" width="190" alt="Threshold (128)" /><br /><sub><b>Threshold (128)</b></sub></td>
    <td align="center"><img src="images/readme/rysy_contrast.jpg" width="190" alt="Contrast (2.0)" /><br /><sub><b>Contrast (2.0)</b></sub></td>
    <td align="center"><img src="images/readme/rysy_sepia.jpg" width="190" alt="Sepia" /><br /><sub><b>Sepia</b></sub></td>
    <td align="center"><img src="images/readme/rysy_poster.jpg" width="190" alt="Poster (9)" /><br /><sub><b>Poster (9)</b></sub></td>
  </tr>
</table>

---

### 3. Convolution Filters Showcase

<table>
  <tr>
    <td align="center" valign="top"><img src="images/readme/rysy_original.jpg" width="340" alt="Original" /><br /><sub><b>Original</b></sub></td>
    <td align="center" valign="top"><img src="images/readme/conv_blur.jpg" width="340" alt="Gaussian Blur (3.0)" /><br /><sub><b>Gaussian Blur (3.0)</b><br />(fine detail smoothed out)</sub></td>
  </tr>
  <tr>
    <td align="center" valign="top"><img src="images/readme/conv_sobel.jpg" width="340" alt="GreyScale, then Sobel" /><br /><sub><b>GreyScale → Sobel</b><br />(every edge, including rock texture)</sub></td>
    <td align="center" valign="top"><img src="images/readme/conv_blur_sobel.jpg" width="340" alt="Gaussian Blur (1.5), then GreyScale, then Sobel" /><br /><sub><b>Gaussian Blur (1.5) → GreyScale → Sobel</b><br />(less texture, main outlines remain)</sub></td>
  </tr>
</table>

> **Sanity check:** a solid-colour image stays unchanged after Gaussian Blur and turns fully black after Sobel. Both cases are checked at startup in `source/main.cpp`.

---

### 4. Interactive Pipeline Example (Original + 6 Steps)

Example CLI session chaining filters step by step:

```mermaid
flowchart LR
    A["0. Original"] --> B["1. Contrast (1.5)"]
    B --> C["2. Poster (8)"]
    C --> D["3. Invert"]
    D --> E["4. Brightness (-50)"]
    E --> F["5. GreyScale"]
    F --> G["6. Sobel"]
```

<table>
  <tr>
    <td align="center"><img src="images/readme/rysy_original.jpg" width="340" alt="0. Original" /><br /><sub><b>0. Original</b></sub></td>
    <td align="center"><img src="images/readme/pipe_step1_contrast.jpg" width="340" alt="1. Contrast (1.5)" /><br /><sub><b>1. Contrast (1.5)</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="images/readme/pipe_step2_poster.jpg" width="340" alt="2. Poster (8)" /><br /><sub><b>2. Poster (8)</b></sub></td>
    <td align="center"><img src="images/readme/pipe_step3_invert.jpg" width="340" alt="3. Invert" /><br /><sub><b>3. Invert</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="images/readme/pipe_step4_brightness.jpg" width="340" alt="4. Brightness (-50)" /><br /><sub><b>4. Brightness (-50)</b></sub></td>
    <td align="center"><img src="images/readme/pipe_step5_greyscale.jpg" width="340" alt="5. GreyScale" /><br /><sub><b>5. GreyScale</b></sub></td>
  </tr>
  <tr>
    <td align="center" colspan="2"><img src="images/readme/pipe_step6_sobel.jpg" width="690" alt="6. Sobel (final)" /><br /><sub><b>6. Sobel (final)</b><br />(posterized sky bands become contour lines)</sub></td>
  </tr>
</table>

> Before each step is applied, the previous image state is pushed onto an in-memory history buffer (`std::vector<ImageBuffer>`), so you can revert changes (`r`) step by step all the way back to the original image.

---

## Roadmap
- [x] Binary PPM (P6) / PGM (P5) I/O & basic point filters
- [x] OOP filter hierarchy (`Filter` → `PointFilter` → concrete filters) & `FilterPipeline`
- [x] Basic OCR preprocessing preset (`GreyScale` → global `Threshold`)
- [x] 2D convolution filters (Gaussian Blur, Sobel edge detection)
- [ ] Otsu / adaptive thresholding for OCR under uneven lighting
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
