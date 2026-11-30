# Vectorization across sequence alignments

## Investigation

The baseline processes 16 independent pairs of sequences one pair at a time. Within each alignment, the dynamic-programming calculation depends on previous scores, which restricts parallelism across adjacent cells. The VTune Hotspots capture identify `compute_alignment` as the dominant function. The Microarchitecture Exploration capture reports 41.4% Core Bound and 0.2% Memory Bound pipeline slots for the P-cores. Its 0% FPU Vector Capacity Usage is not, by itself, proof that integer SIMD is absent.

## Approach

Transpose each input collection from 16 sequences of 200 symbols to 200 positions of 16 symbols. Each position then contains one symbol for every independent alignment. Store the score, horizontal gap, vertical gap and diagonal state as 16-element arrays of `int16_t` and update their lanes in inner loops. Each lane retains the state for its own sequence pair; dependencies between cells of the same alignment remain intact. The 16 scores occupy 256 bits, allowing a compiler to process them with AVX2 integer instructions.

The row loop remains sequential. Intel Advisor labelled that loop scalar while also noting AVX/AVX2 register use. Inspection of the built object showed packed 256-bit instructions including `vpaddw` and `vpmaxsw`, evidence of SIMD arithmetic in the generated code; it does not establish that every operation is vectorized.

## Validation and benchmark

| Measurement | CPU time | Wall time | Runs |
| --- | ---: | ---: | ---: |
| Saved baseline (`baseline.json`) | 1,082.98 µs | 1,084.25 µs | 1 |=
| Transposed, median | 656.00 µs | 700.63 µs | 5 |

The optimized mean CPU time is about 1.92× faster than the saved baseline (47.9% lower); the median is about 1.65× faster (39.4% lower).
