#include "solution.hpp"

// uint16_t checksum(const Blob &blob) {
//   uint16_t acc = 0;
//   for (auto value : blob) {
//     acc += value;
//     acc += acc < value; // add carry
//   }
//   return acc;
// }

uint16_t checksum(const Blob &blob) {
  uint32_t acc = 0;
  for (const auto value : blob) {
    acc += value;
  }

  // sum up two halves of uint32
  auto high = acc >> 16;
  auto low = acc & 0xffff;
  acc = low + high;

  // account for potential overflow
  high = acc >> 16;
  low = acc & 0xffff;
  acc = low + high;

  return static_cast<uint16_t>(acc);
}
