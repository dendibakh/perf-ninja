#include "solution.hpp"

uint16_t checksum(const Blob &blob) {
  uint32_t acc = 0;

    for (auto value : blob) {
        acc += value;
    }

    // Fold upper 16 bits into lower 16 bits
    acc = (acc & 0xFFFF) + (acc >> 16);

    // Handle any remaining carry
    acc = (acc & 0xFFFF) + (acc >> 16);

    return static_cast<uint16_t>(acc);
}
