#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

/*
  NOTES:
  - Header files: Must include <ext/pb_ds/assoc_container.hpp> and <ext/pb_ds/tree_policy.hpp>.
  - Operations:
      * find_by_order(k): Returns iterator to the k-th smallest element (0-BASED: 0 to size - 1).
      * order_of_key(x):  Returns count of elements strictly less than x.
  - Multiset support:
      * Use `less_equal<int>` or store `pair<int, int>` with unique IDs.
  - Complexity: O(log N) for all insertions, deletions, order_of_key, and find_by_order.
*/

#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    if (!(cin >> q))
        return 0;

    ordered_set os;

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int x;
            cin >> x;
            os.insert(x);
        } else if (type == 2) {
            int x;
            cin >> x;
            auto it = os.find(x);
            if (it != os.end())
                os.erase(it);
        } else if (type == 3) {
            int k;
            cin >> k;
            // 0->Based index: *os.find_by_order(k)
            cout << *os.find_by_order(k) << "\n";
        } else if (type == 4) {
            int x;
            cin >> x;
            // Count elements strictly less than x
            cout << os.order_of_key(x) << "\n";
        }
    }

    return 0;
}