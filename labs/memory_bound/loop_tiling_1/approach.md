# Loop tiling approach

The lab transposes a 2000 × 2000 matrix of doubles. The original inner loop
writes `out[i][j]` along a row but reads `in[j][i]` across rows. Each row is a
separate `std::vector`, so consecutive input accesses move between row
allocations. A fetched cache line contains neighbouring elements of a row, but
the original traversal may not revisit them before the line is evicted.

VTune identified the assignment as the hotspot, attributing 91.2% of sampled
CPU time to that line in the hotspots capture. The original microarchitecture
capture reported 60.1% P-core memory bound and 55.1% DRAM bound. These are
different metrics with different denominators and should not be added.

![Original transpose hotspot](vtune-baseline-hotspot.png)

![Original microarchitecture exploration](vtune-baseline.png)

## Tiling

The implementation processes bounded square tiles. Within a tile it retains
the original assignment, but returns to neighbouring elements of the same
input rows after traversing only the tile's rows. `std::min` handles partial
tiles at the edges; validation uses a 2001 × 2001 matrix to exercise them.

The useful data in an input tile and corresponding output tile totals
`2 × tile_size² × sizeof(double)`. For sizes 16, 32, 64, 128 and 256 this is
4, 16, 64, 256 and 1024 KiB respectively. These are data sizes, not guaranteed
cache footprints: alignment, cache-line granularity, row allocation and cache
conflicts matter. L1 and L2 should not simply be added as independent capacity,
as the same data may appear in both levels.

The test machine is an Intel Core i5-12500H, with 48 KiB L1 data cache per
P-core and 32 KiB per E-core. A 32 tile's nominal 16 KiB fits in either L1;
larger tiles may still benefit from reuse at L2 and reduced loop overhead.

## Benchmark results

Measured on 2026-11-30 using the existing GCC/Ninja Debug configuration. The
actual compiler command included `-O3 -march=native` and debug information.
Each version passed `validateLab`; the benchmark used five repetitions with
`--benchmark_min_time=2s`, outside VTune. The table reports the median CPU time
per transpose; speedup is the baseline median divided by the variant median.

| Version | CPU time per iteration | Speedup |
| --- | ---: | ---: |
| Untiled | 10.3 ms | 1.00× |
| 16 | 5.37 ms | 1.92× |
| 32 | 4.75 ms | 2.17× |
| 64 | 4.25 ms | 2.42× |
| 128 | 4.47 ms | 2.30× |
| 256 | 5.56 ms | 1.85× |

The 64 result was the fastest in these measurements. Runs were not pinned to a core, so the 64/128 difference
is not conclusive. The current source uses tile size 64.

## VTune captures

The P-core memory-bound percentages were 71.6%, 74.5%, 60.1%, 48.4% and
63.6% for tile sizes 16, 32, 64, 128 and 256 respectively. These indicate
substantial memory pressure, but they are relative metrics, not a direct
ranking of runtime. The captures retired different numbers of instructions,
so their total CPU times cannot be compared without normalizing for work.

### Tile size 16

![VTune microarchitecture exploration for tile size 16](vtune-tile-16.png)

### Tile size 32

![VTune microarchitecture exploration for tile size 32](vtune-tile-32.png)

### Tile size 64

![VTune microarchitecture exploration for tile size 64](vtune-tile-64.png)

### Tile size 128

![VTune microarchitecture exploration for tile size 128](vtune-tile-128.png)

### Tile size 256

![VTune microarchitecture exploration for tile size 256](vtune-tile-256.png)
