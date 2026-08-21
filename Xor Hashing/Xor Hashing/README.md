# XOR Hashing

This folder contains a compact XOR-hashing template for fast subarray parity checks.

## Idea

Assign each value a random 64-bit key and build a prefix XOR array:

- `pref[i] = pref[i - 1] ^ hash[a[i]]`

For a subarray `[l, r]`, the XOR of its hashed values is:

- `pref[r] ^ pref[l - 1]`

If this value is `0`, then every element in the range appears an even number of times. This is exactly the parity condition behind many balanced-subarray problems.

## Why this works

XOR is its own inverse, so for a multiset of values:

- an element appearing an even number of times cancels out
- an element appearing an odd number of times survives

Thus, if the XOR of all values in the subarray is zero, every value has even frequency inside the range.

## Indexing convention

- Array and queries: `1-based` indexing
- Prefix array: `pref[0] = 0`
- Value mapping: `hash[1..MAX_VAL]`

## Complexity

- Preprocessing: `O(MAX_VAL + N)`
- Query: `O(1)`
- Collision probability: extremely small with 64-bit random keys

## Files in this folder

- `template.cpp`: reusable XOR hashing implementation
- `solution.cpp`: sample contest-style solution using the same idea

## Example usage

For a query `[l, r]`:

```cpp
bool is_even_frequency = (pref[r] ^ pref[l - 1]) == 0ULL;
```

This returns `true` when every value in the segment appears an even number of times.

## Notes

This is a practical contest technique, not a cryptographic hash. The randomization is used only to make collisions negligible in typical competitive programming settings.
