# Image Segmentation (Graph-Based) – Build & Run Guide

## Overview
This project reads a binary PPM (P6) image (`input.ppm`), applies a Gaussian blur, constructs an undirected graph over pixels with 4 + 2 diagonal connectivity, segments it using a Disjoint Set Union (DSU) based criterion, assigns random colors per final component, and writes the segmented image to `trial_1.ppm`.

Main entry point: `segmentImage.cpp`.

## Files

- `ppm2.h`: Minimal PPM (P6) reader/writer and pixel struct.
- `blurring.h` / `blurring.cpp`: Gaussian kernel generation + blur application.
- `pixelToGraph.h` / `pixelToGraph.cpp`: Edge construction between pixels (adjacent + diagonals) with weight = Euclidean RGB distance.
- `segmentGraph.h` / `segmentGraph.cpp`: DSU structure and segmentation logic.
- `segmentImage.cpp`: Orchestrates reading, blurring, graph building, segmentation, coloring, and writing result.

## Build (Windows PowerShell)

Prerequisite: Install a C++ compiler (e.g. MinGW-w64 providing `g++`). Ensure `g++ --version` works in your PowerShell.

Compile all translation units (you can also merge headers-only but safer to include .cpp sources):

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -o segmentImage.exe segmentImage.cpp blurring.cpp pixelToGraph.cpp segmentGraph.cpp
```

Note: Currently `segmentImage.cpp` includes the headers which contain implementations; in this setup, only `segmentImage.cpp` strictly needs compiling because other `.cpp` files duplicate definitions. For clarity and future separation, prefer keeping implementations only in `.cpp` files and declarations in headers.

If you see duplicate symbol linker errors after refactoring, ensure each function/class has a single definition and that headers only contain declarations.

## Run

Place a binary PPM (P6) image named `input.ppm` in the project directory.

```powershell
./segmentImage.exe
```

Output:

- Segmented image written to `trial_1.ppm`.
- Console prints number of unique components.

## Adjusting Parameters

Inside `segmentImage.cpp`:

- `sigma`: Controls Gaussian blur smoothness.
- `kernel`: Kernel size (must be odd). Currently set to 3.
- `segmentGraph(..., edges, 500)`: The `k` parameter impacts internal thresholds (larger = fewer merges, more segments).
- `checkMinSize(..., 20)`: Post-process merges small segments below a size threshold; increase to remove tiny regions.

## PPM Format Expectations

The loader expects: header `P6`, width, height, max color (usually 255), then raw RGB bytes.
If loading fails, confirm file is binary P6, not ASCII P3.

## Troubleshooting

| Issue | Cause | Fix |
|-------|-------|-----|
| `Error opening file` | Missing `input.ppm` | Place correct P6 image in directory. |
| All black / odd colors | Using ASCII (P3) PPM | Convert to P6 or export correctly. |
| Few giant segments | `k` too large | Lower `k` (e.g. 300). |
| Too many tiny segments | `k` too small or min size low | Raise `k` or increase min size in `checkMinSize`. |

## Suggested Improvements (Future Work)

- Add command-line args: `--in input.ppm --out output.ppm --sigma 0.5 --k 500 --min 20`.
- Validate PPM header and handle different `max_color` scales (normalize if not 255).
- Replace use of `char` for color with `uint8_t` to avoid signedness surprises.
- Optimize edge construction (reserve size, avoid repeated casts subtracting `'0'` which is incorrect for binary data—currently treating raw bytes as ASCII digits). This is a bug: subtracting `'0'` should be removed for proper color values.

## Known Quirk / Bug

In `pixelToGraph.h` and `pixelToGraph.cpp`, pixel channel values are converted via `pixels[b].r - '0'`. For raw binary PPM bytes this is wrong and shifts values by 48. Remove `-'0'` to use actual raw intensities.

