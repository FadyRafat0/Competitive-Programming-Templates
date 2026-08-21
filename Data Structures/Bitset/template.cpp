#include <bits/stdc++.h>
using namespace std;

/*
  ========================================================================
  std::bitset Competitive Programming Reference Sheet
  ========================================================================

  Creation:
  bitset<N> b;       -> Creates a bitset of size N, all 0s. [O(N / 64)]
  bitset<N> b(val);  -> Creates a bitset initialized with integer val.

  Iteration / Querying:
  b._Find_first()    -> Returns index of the first 1. Returns N if empty. [O(N / 64)]
  b._Find_next(i)    -> Returns index of the first 1 strictly after index i. [O(N / 64)]
  b.count()          -> Returns the total number of 1s. [O(N / 64)]
  b.any()            -> Returns true if at least one bit is 1. [O(N / 64)]
  b.none()           -> Returns true if all bits are 0. [O(N / 64)]
  b.all()            -> Returns true if all bits are 1. [O(N / 64)]

  Element Access & Modification:
  b[i]               -> Accesses or modifies the bit at index i. [O(1)]
  b.set()            -> Sets all bits to 1. [O(N / 64)]
  b.set(i)           -> Sets only bit i to 1. [O(1)]
  b.reset()          -> Sets all bits to 0. [O(N / 64)]
  b.reset(i)         -> Sets only bit i to 0. [O(1)]
  b.flip()           -> Toggles all bits (0s to 1s, 1s to 0s). [O(N / 64)]
  b.flip(i)          -> Toggles only bit i. [O(1)]

  Bitwise Operators [O(N / 64)]:
  &, |, ^, ~         -> Bitwise AND, OR, XOR, NOT.
  <<, >>             -> Shifts bitset left or right by k positions.
  ========================================================================
*/

// Example pattern: Fast iteration over all active bits
template <size_t N>
void iterate_bits(const bitset<N>& b) {
    for (int i = b._Find_first(); i < (int)N; i = b._Find_next(i)) {
        // Process bit index i
    }
}