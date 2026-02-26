/*
 * Segment Tree with Lazy Propagation — Range Update + Range Query (Sum)
 * Based on Striver's (takeUforward) teaching.
 *
 * Lazy Propagation allows us to perform RANGE UPDATES in O(log n) instead of
 * updating each element individually. The idea is to defer (or "lazily" postpone)
 * the updates to child nodes until they are actually needed.
 *
 * Key concept:
 *   - lazy[ind] stores the pending update for the node at index 'ind'.
 *   - Before processing any node's children, we "push down" any pending
 *     lazy values to the children. This ensures correctness.
 *
 * Operations:
 *   build()    — O(n)     — Constructs the segment tree from an array.
 *   update()   — O(log n) — Adds 'val' to all elements in range [l, r].
 *   query()    — O(log n) — Returns the sum of elements in range [l, r].
 *   pushDown() — O(1)     — Propagates pending lazy updates to children.
 */

#include <bits/stdc++.h>
using namespace std;

class SegmentTreeLazy {
    vector<int> seg;   // Segment tree array
    vector<int> lazy;  // Lazy propagation array
    int n;              // Size of original array

    /*
     * build(ind, low, high, arr):
     *   Same as the simple segment tree build.
     *   Recursively builds the tree from the input array.
     */
    void build(int ind, int low, int high, vector<int>& arr) {
        if (low == high) {
            seg[ind] = arr[low];
            return;
        }
        int mid = (low + high) / 2;
        build(2 * ind + 1, low, mid, arr);
        build(2 * ind + 2, mid + 1, high, arr);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }

    /*
     * pushDown(ind, low, high):
     *   If there is a pending lazy update at node 'ind', propagate it
     *   down to its two children.
     *
     *   For a sum segment tree with additive updates:
     *   - Left child covers (mid - low + 1) elements, so its segment value
     *     increases by lazy[ind] * (mid - low + 1).
     *   - Right child covers (high - mid) elements, so its segment value
     *     increases by lazy[ind] * (high - mid).
     *   - Both children inherit the lazy value (added to their own lazy).
     *   - Clear the lazy value at the current node after pushing down.
     */
    void pushDown(int ind, int low, int high) {
        if (lazy[ind] != 0) {
            int mid = (low + high) / 2;

            // Push to left child
            seg[2 * ind + 1] += lazy[ind] * (mid - low + 1);
            lazy[2 * ind + 1] += lazy[ind];

            // Push to right child
            seg[2 * ind + 2] += lazy[ind] * (high - mid);
            lazy[2 * ind + 2] += lazy[ind];

            // Clear current node's lazy value
            lazy[ind] = 0;
        }
    }

    /*
     * update(ind, low, high, l, r, val):
     *   Adds 'val' to every element in the range [l, r].
     *
     *   Three cases:
     *   1. No overlap:       Current range is completely outside [l, r]. Do nothing.
     *   2. Complete overlap: Current range is completely inside [l, r].
     *                        Update segment value by val * (number of elements),
     *                        and store 'val' in lazy for deferred propagation.
     *   3. Partial overlap:  Push down any pending lazy, recurse on children,
     *                        and recalculate current node after children are updated.
     */
    void update(int ind, int low, int high, int l, int r, int val) {
        // No overlap
        if (r < low || high < l) return;

        // Complete overlap
        if (l <= low && high <= r) {
            seg[ind] += val * (high - low + 1);
            lazy[ind] += val;
            return;
        }

        // Partial overlap — must push down before going deeper
        pushDown(ind, low, high);
        int mid = (low + high) / 2;
        update(2 * ind + 1, low, mid, l, r, val);
        update(2 * ind + 2, mid + 1, high, l, r, val);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }

    /*
     * query(ind, low, high, l, r):
     *   Returns the sum of elements in [l, r].
     *   Same three-case logic as standard segment tree, but we must
     *   push down lazy values before recursing into children.
     */
    int query(int ind, int low, int high, int l, int r) {
        // No overlap
        if (r < low || high < l) return 0;

        // Complete overlap
        if (l <= low && high <= r) return seg[ind];

        // Partial overlap — push down, then recurse
        pushDown(ind, low, high);
        int mid = (low + high) / 2;
        int left = query(2 * ind + 1, low, mid, l, r);
        int right = query(2 * ind + 2, mid + 1, high, l, r);
        return left + right;
    }

public:
    /*
     * Constructor:
     *   Allocates 4*n space for both seg[] and lazy[],
     *   initializes lazy to 0, and builds the tree from arr.
     */
    SegmentTreeLazy(vector<int>& arr) {
        n = arr.size();
        seg.resize(4 * n, 0);
        lazy.resize(4 * n, 0);
        build(0, 0, n - 1, arr);
    }

    // Public wrapper: Add 'val' to all elements in range [l, r]
    void update(int l, int r, int val) {
        update(0, 0, n - 1, l, r, val);
    }

    // Public wrapper: Get sum of elements in range [l, r]
    int query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
};

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    SegmentTreeLazy st(arr);

    // Query sum of range [1, 3] => 2 + 3 + 4 = 9
    cout << st.query(1, 3) << endl;

    // Range update: add 10 to all elements in [1, 3]
    // arr becomes {1, 12, 13, 14, 5}
    st.update(1, 3, 10);

    // Query sum of range [1, 3] => 12 + 13 + 14 = 39
    cout << st.query(1, 3) << endl;

    return 0;
}
