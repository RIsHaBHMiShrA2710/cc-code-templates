/*
 * Segment Tree — Simple (Range Sum Query + Point Update)
 * Based on Striver's (takeUforward) teaching.
 *
 * A Segment Tree is a binary tree used for storing intervals or segments.
 * It allows querying which of the stored segments contain a given point,
 * and it supports efficient range queries and point updates in O(log n) time.
 *
 * The tree is stored in an array of size 4*n (to safely hold all nodes).
 * For a node at index 'ind':
 *   - Left child  = 2*ind + 1
 *   - Right child = 2*ind + 2
 *
 * Operations:
 *   build()  — O(n)     — Constructs the segment tree from an array.
 *   query()  — O(log n) — Returns the sum of elements in range [l, r].
 *   update() — O(log n) — Updates the value at a specific index.
 */

#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    vector<int> seg;  // The segment tree array
    int n;             // Size of the original input array

    /*
     * build(ind, low, high, arr):
     *   Recursively builds the segment tree.
     *   - ind:  Current index in the segment tree array.
     *   - low:  Left boundary of the current segment.
     *   - high: Right boundary of the current segment.
     *   - arr:  The original input array.
     *
     *   Base case: When low == high, we've reached a leaf node,
     *              so we store arr[low] at seg[ind].
     *   Recursive: Split the range into two halves, build both children,
     *              then combine (sum) them to get the current node's value.
     */
    void build(int ind, int low, int high, vector<int>& arr) {
        if (low == high) {
            seg[ind] = arr[low];
            return;
        }
        int mid = (low + high) / 2;
        build(2 * ind + 1, low, mid, arr);       // Build left child
        build(2 * ind + 2, mid + 1, high, arr);  // Build right child
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];  // Merge: sum of children
    }

    /*
     * query(ind, low, high, l, r):
     *   Returns the sum of elements in the range [l, r].
     *   - ind:  Current index in the segment tree array.
     *   - low, high: The range that the current node represents.
     *   - l, r: The query range we're interested in.
     *
     *   Three cases:
     *   1. No overlap:       The current range [low, high] is completely outside [l, r].
     *                        Return 0 (identity for sum).
     *   2. Complete overlap:  [low, high] is completely inside [l, r].
     *                        Return seg[ind] directly.
     *   3. Partial overlap:  Split and query both children, then sum the results.
     */
    int query(int ind, int low, int high, int l, int r) {
        // No overlap
        if (r < low || high < l) return 0;

        // Complete overlap
        if (l <= low && high <= r) return seg[ind];

        // Partial overlap
        int mid = (low + high) / 2;
        int left = query(2 * ind + 1, low, mid, l, r);
        int right = query(2 * ind + 2, mid + 1, high, l, r);
        return left + right;
    }

    /*
     * update(ind, low, high, i, val):
     *   Updates the element at index 'i' to value 'val'.
     *   - ind:  Current index in the segment tree array.
     *   - low, high: The range that the current node represents.
     *   - i:    The index in the original array to update.
     *   - val:  The new value.
     *
     *   We traverse down to the leaf node corresponding to index 'i',
     *   update it, and then propagate the change upward by recalculating
     *   the sum at each ancestor node.
     */
    void update(int ind, int low, int high, int i, int val) {
        if (low == high) {
            // Reached the leaf node for index 'i'
            seg[ind] = val;
            return;
        }
        int mid = (low + high) / 2;
        if (i <= mid)
            update(2 * ind + 1, low, mid, i, val);      // Go to left child
        else
            update(2 * ind + 2, mid + 1, high, i, val);  // Go to right child

        // After updating the child, recalculate current node
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }

public:
    /*
     * Constructor: Takes the input array, sets 'n', allocates 4*n space
     * for the segment tree, and builds it.
     */
    SegmentTree(vector<int>& arr) {
        n = arr.size();
        seg.resize(4 * n);
        build(0, 0, n - 1, arr);
    }

    // Public wrapper for range sum query on [l, r]
    int query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }

    // Public wrapper for point update at index 'i' with value 'val'
    void update(int i, int val) {
        update(0, 0, n - 1, i, val);
    }
};

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    SegmentTree st(arr);

    // Query sum of range [1, 3] => 2 + 3 + 4 = 9
    cout << st.query(1, 3) << endl;

    // Update index 2 to 10: arr becomes {1, 2, 10, 4, 5}
    st.update(2, 10);

    // Query sum of range [1, 3] => 2 + 10 + 4 = 16
    cout << st.query(1, 3) << endl;

    return 0;
}
