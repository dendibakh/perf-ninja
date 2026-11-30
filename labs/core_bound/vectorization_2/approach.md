# Vectorizing the checksum

## Approach

The original loop folds a carry back into the 16-bit accumulator after every addition. Each iteration depends on the previous result and its carry. The revised loop accumulates the inputs in a 32-bit unsigned integer, then folds the upper 16 bits into the lower 16 bits twice to account for a possible carry from the first fold. The simpler addition loop permits auto-vectorization; the generated instructions have not been inspected here.

This implementation relies on the fixed input size of 65,536 elements. Even if every element is 65,535, the largest sum is 65,536 × 65,535 = 4,294,901,760, which fits in `uint32_t`. If `N` increases, the accumulator may overflow and this implementation would need wider accumulation or periodic carry handling.

## Validation and benchmark

| Measurement | CPU time | Wall time |
| --- | ---: | ---: |
| Saved baseline | 31.74 µs | 31.86 µs |
| Revised, median | 2.83 µs | 2.84 µs |

The revised median CPU time is approximately 11.2× faster, or 91.1% lower, than the saved baseline.
