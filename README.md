# Grayscale Image Converter (C + x86-64 Assembly)
By Edriene James Paingan & Franz Magbitang S30D

This project converts grayscale image pixel values from 8-bit unsigned integers (`uint8_t`, range `0` to `255`) to double-precision floating-point values (`double`, range `0.0` to `1.0`) using C for I/O, memory management, and validation, and x86-64 NASM assembly with scalar SIMD instructions for the conversion kernel.

Each pixel is converted using the ratio-and-proportion formula:

f/i = 1/255

Rewritten in terms of f:

f = i/255

where i is the integer pixel value and f is the resulting double-precision pixel value.

---

## Project Structure

* `GrayscaleConverter/main.c` — Handles user input (manual or random), dynamic memory allocation, output display, C reference correctness verification, and high-resolution performance benchmarking (`QueryPerformanceCounter`).
* `GrayscaleConverter/grayscale.h` — Declares the `imgCvtGrayIntToDouble()` function prototype.
* `GrayscaleConverter/grayscale.asm` — Implements `imgCvtGrayIntToDouble()` in x86-64 NASM assembly using scalar SIMD registers and floating-point instructions.
* `GrayscaleConverter.sln` / `GrayscaleConverter.vcxproj` — Visual Studio solution and project files configured for x64 builds.

---


## How to Build and Run

**Prerequisites:** Windows, Visual Studio 2022 (Desktop development with C++), and NASM.

1. Open `GrayscaleConverter.sln` in Visual Studio.
2. Ensure the NASM path under `grayscale.asm` → **Properties → Custom Build Tool → General → Command Line** matches your installation. The project currently uses `C:\Program Files (x86)\SASM\NASM\nasm.exe`.
3. Set the solution configuration to `Release` and platform to `x64`.
4. Build (`Ctrl + Shift + B`) and run (`Ctrl + F5`).
5. Enter the image height and width, then choose Mode `1` (Manual Input) or Mode `2` (Random Input).
6. The program converts the image, verifies correctness, and automatically runs 30-trial assembly benchmarks for `10×10`, `100×100`, and `1000×1000` images.


---

## x86-64 Assembly Explanation (`grayscale.asm`)

The assembly kernel implements the C-callable function:

```c
void imgCvtGrayIntToDouble(const uint8_t* input, double* output, size_t count);
```

### Windows x64 Calling Convention & Register Usage
* **`RCX`** — Pointer to the input `uint8_t` pixel array.
* **`RDX`** — Pointer to the output `double` pixel array.
* **`R8`** — Total number of pixels (`width * height`).
* **`R9`** — Loop index counter (`0` to `count - 1`).
* **`EAX`** — Holds each zero-extended 8-bit pixel before conversion.
* **`XMM0`** — Scalar SIMD register used for integer-to-double conversion and division.
* **`XMM1`** — Scalar SIMD register holding the constant divisor `255.0`.

Because this is a leaf function and only modifies volatile (caller-saved) registers (`EAX`, `R9`, `XMM0`, `XMM1`), no stack frame or nonvolatile register save/restore prologue is required.

### Per-Pixel Conversion Pipeline
For each pixel index `R9 < R8`:
1. `MOVZX EAX, byte [RCX + R9]` — Reads one unsigned 8-bit pixel and zero-extends it into `EAX`.
2. `XORPD XMM0, XMM0` — Clears `XMM0` to break any false partial-register dependency from the previous iteration.
3. `CVTSI2SD XMM0, EAX` — Converts the integer pixel in `EAX` to a scalar double-precision float in `XMM0`.
4. `DIVSD XMM0, XMM1` — Divides the pixel value by `255.0` using scalar SIMD floating-point division.
5. `MOVSD [RDX + R9*8], XMM0` — Stores the 8-byte `double` result into `output[R9]`.

### Optimizations Applied (from the first working iteration)
1. `255.0` is loaded once into `XMM1` (`MOVSD XMM1, [rel divisor]`) before the loop instead of reading from memory on every iteration, taking out up to 1,000,000 redundant memory loads per call.
2. Inserting `XORPD XMM0, XMM0` before `CVTSI2SD` breaks the partial-register dependency on the upper 64 bits of `XMM0`. This allows for overlapping computation on division instead of waiting for each division to finish completely. (Instruction level parallelism)

---

## Performance Results & Analysis

All measurements were recorded using the **Release | x64** build configuration. Each image size was timed over **30 trials** (excluding memory allocation, random number generation, and printing), with repeated inner calls to reduce timer noise.

| Image Size | Pixels | Trials | Repeats / Trial | Avg ASM Time (ms) | Time per Pixel (ns) | Correctness Check |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| 10*10 | 100 | 30 | 5,000 | `0.000096` | `0.96` | PASSED (100/100) |
| 100*100 | 10,000 | 30 | 200 | `0.008658` | `0.87` | PASSED (10000/10000) |
| 1000*1000 | 1,000,000 | 30 | 5 | `0.876575` | `0.88` | PASSED (1000000/1000000) |

### Performance Analysis
* **Linear $O(N)$ Scaling:** Increasing the pixel count by 100x from 10\*10 to 100\*100 increases the average execution time by **~90.2x** (`0.000096 ms` to `0.008658 ms`). Increasing it another 100x to 1000*1000 increases runtime by **~101.2x** (`0.008658 ms` to `0.876575 ms`).
* The per-pixel cost drops slightly from `0.96 ns` at 10\*10 to `0.87 ns` at 100\*100 because function call and loop startup overhead are spread out (amortized) across more iterations, while the entire working set (~90 KB) still fits comfortably in L1/L2 cache.
* **Cache and Memory Behavior:** At 1000\*1000, the buffers occupy roughly 9 MB total (1 MB for `uint8_t` input plus 8 MB for `double` output), exceeding L1/L2 cache capacity. However, it is observed that the per-pixel time is still at `0.88 ns` (within 0.01 ns of the 100*100 run).
* **Correctness:** Every benchmark size and manual test case passed the C reference check within a $10^{-12}$ floating-point tolerance.

---

## Program Output

![Program Output and Benchmarks](images/output_release_x64.png)

---

## Walkthrough Video

* https://drive.google.com/file/d/19AUNJWp6VAwMD9oCf-7Y4xlIwusKYGlg/view?usp=sharing

## Working Backup Video Link

* https://drive.google.com/file/d/1lLs84acm-BCZWB_v0hNvfnGdST_vMDM0/view?usp=sharing
