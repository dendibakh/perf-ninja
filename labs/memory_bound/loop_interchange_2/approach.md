# Loop interchange approach

## Finding the hotspot

VTune identified `filterVertically` as the hotspot: it attributed 9.742 seconds
of CPU time to the vertical pass versus 0.122 seconds to the horizontal pass
over the profiling run. These are totals across benchmark iterations.

![VTune hotspot profile](vtune-hotspot-1.png)

![VTune hotspot source view](vtune-hotspot-2.png)

In the middle of the vertical pass, the original loop order was `c → r → i`.
As `i` advanced, `input[(r - radius + i) * width + c]` moved by one image
row. This stride made poor use of adjacent pixels in each cache line.

## Interchanging the loops

The middle section now uses `r → i → c`, so the innermost loop reads adjacent
pixels across a row. An array of accumulators retains a separate sum for each
column while iterating over kernel elements. The top and bottom edges retain
their partial-kernel calculations.

The accumulator is a `width`-element vector, reused for every row. It is cleared
before accumulating the kernel contributions for that row, and `dot[c]` holds
the sum for column `c`. For the 6856-pixel-wide input this uses about 27 KiB,
instead of about 112 MiB for the earlier multi-row accumulator.

## Results

The saved baseline and subsequent benchmark reported 273.0 ms and 53.2 ms
elapsed per iteration respectively, a 5.13× speedup. CPU times were 271.3 ms
and 53.2 ms. `validateLab` passed for the implementation measured in the later
run.

![VTune memory analysis](vtune-memory-analysis.png)

Reusing a single row reduced the saved benchmark's elapsed time from 53.18 ms
to 17.94 ms per iteration (2.96× faster). Against the original 273.0 ms
baseline, that is 15.22× faster. CPU time fell from 53.19 ms to 17.96 ms for
the single-row change. `validateLab` passed with the current implementation.
