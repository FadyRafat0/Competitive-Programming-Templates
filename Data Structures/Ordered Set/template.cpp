#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;

/*
  Policy-Based Data Structure: Ordered Set
  -----------------------------------------
  * Key Operations (all O(log N)):
      - os.insert(val);
      - os.erase(iterator or val);
      - os.find_by_order(k):
          * 0->Based rank.
          * Returns iterator to the k-th smallest element (0 to size - 1).
      - os.order_of_key(x):
          * Returns number of elements strictly LESS than x (rank of x).

  * For Multiset:
      - Change `less<T>` to `less_equal<T>`, OR
      - Use `tree<pair<T, int>, ...>` with unique IDs to safely support erase.
*/

#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>