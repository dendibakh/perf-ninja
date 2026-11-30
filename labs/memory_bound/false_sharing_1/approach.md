# False sharing: per-thread accumulators

## Investigation and change

Each OpenMP thread updates its own atomic counter on every loop iteration. Originally, adjacent `Accumulator` objects were packed together in a vector, allowing different threads' counters to share a cache line. Repeated atomic updates can then cause the line to move between cores even though the counters are independent.

The change applies `alignas(64)` to `Accumulator`. Each vector element now has at least 64-byte alignment and a size that is a multiple of 64 bytes, separating counters on a machine with 64-byte cache lines. The atomic operation remains in the loop. This assumes a 64-byte cache line; other systems may need a different alignment.

## Benchmark and validation

The Google Benchmark results on the same reported 16-logical-CPU host, are:

| `bench1/real_time` | Time per iteration | CPU time per iteration | Iterations |
| --- | ---: | ---: | ---: |
| Baseline | 205.58 ms | 168.53 ms | 14 |
| Aligned | 29.61 ms | 20.89 ms | 89 |

The result is approximately **6.94× faster**, or **85.6% less time per iteration**

## VTune evidence

The supplied baseline Hotspots view attributed most CPU time to atomic `operator+=`

| P-core measurement | Baseline | After alignment |
| --- | ---: | ---: |
| Memory Bound | 91.4% of pipeline slots | 40.6% of pipeline slots |
| L3 Bound | 52.4% of clockticks | 1.1% of clockticks |
| `MEM_LOAD_L3_HIT_RETIRED.XSNP_FWD` | ~190.6 million | ~4.6 million |
| `OFFCORE_REQUESTS_OUTSTANDING.CYCLES_WITH_DEMAND_RFO` | ~114.3 billion | ~1.19 billion |
| `MEM_INST_RETIRED.LOCK_LOADS` | ~628 million | ~3.92 billion |

The large reduction in forwarded loads and cycles with outstanding ownership requests, despite more recorded locked loads, is consistent with reduced coherence contention. The event counts are sampled and scaled, the collections used different analysis types and amounts of work, and they do not independently identify the counters' cache lines. The later L1 Bound figure was 53.3% of clockticks; this alone does not identify a new bottleneck. VTune elapsed times are not directly comparable as benchmark results.
