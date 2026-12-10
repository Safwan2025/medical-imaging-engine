# MedFrame — Medical Imaging Engine

A modern C++20 learning and portfolio project exploring a deterministic, bounded image-processing pipeline for synthetic endoscopy-like frames.

**Educational engineering prototype only. Not a medical device. No real patient data, diagnosis or clinical use.** AI-assisted implementation; native build/test status must be checked in Actions.

**[Launch interactive browser demo](https://safwan-medical-imaging-engine-scriptsocean1-8042s-projects.vercel.app)** (JavaScript simulation; native code is built separately.)

## What it demonstrates
- RAII and contiguous frame ownership, defensive dimension and buffer checks.
- Deterministic synthetic frame source, contrast/brightness saturation, 3×3 blur, grayscale PGM export.
- CMake, GCC/Clang, CTest, Linux CI; optional CUDA brightness kernel and parity sample.
- Documented architecture and requirement-to-test traceability.

## Quick start (Linux)
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/frame_demo synthetic.pgm
```

Optional CUDA (requires CUDA toolkit, compatible GPU and driver): configure with `-DENABLE_CUDA=ON`, build, then run CTest. CUDA is not the default and has not been validated on hardware here.

## Demo
Open [the browser simulation](demo/index.html) locally; it illustrates equivalent processing concepts in JavaScript, not native C++ execution. The native CLI writes an actual grayscale file.

[Architecture](docs/architecture.md) · [Verification](docs/verification.md)

Companion projects: [Qt/QML console](https://github.com/Safwan2025/medical-endoscopy-qt-qml) · [Verification lab](https://github.com/Safwan2025/medtech-software-verification).
