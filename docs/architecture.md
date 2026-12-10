# Architecture and engineering decisions

Synthetic source → bounded grayscale Frame → pointwise brightness/contrast → edge-replicating 3×3 box filter → PGM sink.

The frame owns contiguous memory. Validation is performed at public processing boundaries. No pointers to caller-owned buffers escape. The 4096×4096 limit bounds memory use; each stage owns one output buffer. Processing is sequential and deterministic, avoiding concurrency and ownership risks at this stage.

## Optional CUDA
A separate CUDA kernel demonstrates saturating brightness on a device buffer. It is not selected by the CPU pipeline. CUDA hardware and toolkit are required for its parity test. No GPU acceleration or performance claim is made.

## Future work
A bounded producer/consumer queue, video decoder, measured end-to-end latency, device-disconnection handling and CPU/GPU numerical parity across randomized frames. No medical image interpretation or diagnostic algorithm is implemented.
