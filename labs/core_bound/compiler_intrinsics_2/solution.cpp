#include "solution.hpp"
#include <iostream>
#include <arm_neon.h>

// Find the longest line in a file.
// Implementation uses ternary operator with a hope that compiler will
// turn it into a CMOV instruction.
// The code inside the inner loop is equivalent to:
/*
if (s == '\n') {
  longestLine = std::max(curLineLength, longestLine);
  curLineLength = 0;
} else {
  curLineLength++;
}*/
unsigned solution(const std::string &inputContents) {
  unsigned longestLine = 0;
  unsigned curLineLength = 0;
  unsigned inputLength = inputContents.size();
  unsigned pos = 0;

  uint8x8_t endLine = vdup_n_u8(10);
  for (pos = 0; pos + 8 < inputLength; pos += 8) {
      uint8x8_t character = vld1_u8(reinterpret_cast<const uint8_t *>(&inputContents[pos]));
      uint8x8_t isEndLine = vceq_u8(character, endLine);
      bool isContainEnd = vmaxv_u8(isEndLine) != 0;
      if (isContainEnd) {
        for (unsigned i = pos; i < pos + 8; i++) {
          curLineLength = (inputContents[i] == '\n') ? 0 : curLineLength + 1;
          longestLine = std::max(curLineLength, longestLine);
        }
      } else {
        curLineLength += 8;
        longestLine = std::max(longestLine, curLineLength);
      }

  }
  for (; pos < inputLength; pos++) {
    char s = inputContents[pos];
    curLineLength = (s == '\n') ? 0 : curLineLength + 1;
    longestLine = std::max(curLineLength, longestLine);
  }

  return longestLine;
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            263 us          284 us         9881

-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            155 us          168 us        16654
*/