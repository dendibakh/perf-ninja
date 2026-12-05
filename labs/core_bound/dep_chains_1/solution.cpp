#include "solution.hpp"
#include <array>
#include <iostream>

unsigned getSumOfDigits(unsigned n) {
  unsigned sum = 0;
  while (n != 0) {
    sum = sum + n % 10;
    n = n / 10;
  }
  return sum;
}

// Task: lookup all the values from l2 in l1.
// For every found value, find the sum of its digits.
// Return the sum of all digits in every found number.
// Both lists have no duplicates and elements placed in *random* order.
// Do NOT sort any of the lists. Do NOT store elements in a hash_map/sets.

// Hint: Traversing a linked list is a long data dependency chain:
//       to get the node N+1 you need to retrieve the node N first.
//       Think how you can execute multiple dependency chains in parallel.

#include <vector>

unsigned solution(List *l1, List *l2) {
  unsigned retVal = 0;

  List *head2 = l2;
  std::vector<unsigned> value;
  while (l1) {
    value.push_back(l1->value);
    l1 = l1->next;
  }
  while (l2) {
    for (auto x : value) {
      if (x == l2->value) {
        retVal += getSumOfDigits(x);
      }
    }
    l2 = l2->next;
  }
  // // O(N^2) algorithm:
  // for (int i = 0; i < value.size(); i += 2) {
  //   List *ptr1 = head2, *ptr2 = head2;
  //   bool add1 = false, add2 = false;
  //   while (ptr)
  // }
  // while (l1) {
  //   unsigned v = l1->value;
  //   l2 = head2;
  //   while (l2) {
  //     if (l2->value == v) {
  //       retVal += getSumOfDigits(v);
  //       break;
  //     }
  //     l2 = l2->next;
  //   }
  //   l1 = l1->next;
  // }

  return retVal;
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           67.8 ms         73.7 ms           38
*/