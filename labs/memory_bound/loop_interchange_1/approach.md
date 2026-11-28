# Loop interchange approach

The original `i-j-k` loop walks down a column of the row-major matrix B, with a
1,600-byte stride between accesses. Interchanging `j` and `k` gives an `i-k-j`
loop that traverses rows of B and the result contiguously, improving spatial
locality.

VTune confirmed that `multiply` is the hotspot.

## Before: i-j-k

The highlighted `add rax, 0x640` advances the B address by 1,600 bytes, one
row of 400 floats. `add rdx, 0x4` advances through A by one float.

![Original loop and its assembly](before-interchange.png)

## After: i-k-j

The highlighted `add rax, 0x4` advances the inner-loop offset by one float.

![Interchanged loop and its assembly](after-interchange.png)

These screenshots illustrate the generated access pattern.
