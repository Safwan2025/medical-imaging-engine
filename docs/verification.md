# Verification plan

| Requirement | Evidence |
| --- | --- |
| R1: Reject zero and oversized dimensions | frame_tests |
| R2: Preserve identity settings | frame_tests |
| R3: Saturate brightness without wraparound | frame_tests |
| R4: Replicate border pixels for convolution | frame_tests |
| R5: Deterministic generated data, varying with sequence | frame_tests |
| R6: Reject malformed frame buffers and NaN contrast | frame_tests |
| R7: GPU saturation sample | cuda_tests (optional hardware) |

Run CTest locally or inspect the CI run. The browser demonstration is an independently implemented visual illustration, not evidence that the C++ or CUDA code ran in the browser. No regulatory compliance or clinical performance is asserted.
