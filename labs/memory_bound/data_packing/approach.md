# Data packing approach

## Observation

VTune attributed 45.3% of CPU time in the original source view to the call to `std::shuffle`. The sort reads `i` as its key, but shuffle and counting sort move complete `S` objects, including their other fields. Reducing the object size can reduce the amount of data moved and improve cache locality.

## Change

The current `S` uses a `float` for `d`, 14 unsigned bits for `l`, 7 unsigned bits each for `i` and `s`, and one `bool` bit for `b`. Initialization generates values from 0 to 99; validation also checks the endpoint 100, making the maximum checked product 10,000. The chosen unsigned widths cover those values. Validation permits a small difference for `d`.

With the configured GCC toolchain, `sizeof(S)` is **12 bytes**, verified by a compile-time assertion. Bit-field allocation is implementation-dependent; the different `bool` type prevents assuming the 8-byte layout described in the README on this build.

## Verification and benchmark

- `cmake --build . --config Release --target validateLab`: **Validation Successful**.
- Saved original baseline (`baseline.json`): 40-byte layout, one repetition, 72 iterations, **36.46 ms CPU** and **36.72 ms real time** per iteration.
- Current 12-byte layout: five repetitions, 256 iterations each, **10.5 ms median CPU** and **10.6 ms median real time** per iteration; CPU standard deviation 0.111 ms.
- Comparing the saved baseline with the current median gives approximately **3.47x speedup**, or **71.2% less CPU time**. This is an indicative comparison, not a controlled statistical result: the baseline has only one repetition and its build settings cannot be established from the JSON alone.
