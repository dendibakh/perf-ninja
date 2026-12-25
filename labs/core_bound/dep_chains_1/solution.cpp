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

static std::vector<unsigned> traverse(List* l2) {
  std::vector<unsigned> ans{};
  while (l2) {
    ans.push_back(l2->value);
    l2 = l2->next;
  }
  return ans;
}

unsigned solution(List *l1, List *l2) {
  unsigned retVal = 0;

  // List *head2 = l2;
  std::vector<unsigned> l1Vec = traverse(l1);
  std::vector<unsigned> l2Vec = traverse(l2);

  // O(N^2) algorithm:
  int ind = 0;
  int l1Index = 0;
  while (l1Index < l1Vec.size()) {
    unsigned v = l1Vec[l1Index];
    ind = 0;
    while (ind < l2Vec.size()) {
      if (l2Vec[ind] == v) {
        retVal += getSumOfDigits(v);
        break;
      }
      ind ++;
    }
    l1Index ++;
  }

  return retVal;
}
