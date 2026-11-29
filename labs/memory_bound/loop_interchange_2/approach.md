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

The current implementation allocates an accumulator for multiple image rows,
although it processes one row at a time.

## Results and next experiment

The saved baseline and subsequent benchmark reported 273.0 ms and 53.2 ms
elapsed per iteration respectively, a 5.13× speedup. CPU times were 271.3 ms
and 53.2 ms. `validateLab` passed for the implementation measured in the later
run.

![VTune memory analysis](vtune-memory-analysis.png)

The next experiment is to reuse a `width`-element accumulator, clearing it for
each row. Validate and benchmark that change, then compare a new profile under
similar conditions. This smaller accumulator is a hypothesis, not yet a
measured improvement.
