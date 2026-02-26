/*
 * Disjoint Set Union (Union Find) — Union by Rank, Union by Size, Path Compression
 * Based on Striver's (takeUforward) G-46 teaching.
 *
 * A Disjoint Set (or Union-Find) is a data structure that keeps track of
 * a collection of non-overlapping (disjoint) sets. It supports two main operations
 * very efficiently (nearly O(1) amortized with path compression + union by rank/size):
 *
 *   1. Find:  Determine which set a particular element belongs to.
 *   2. Union: Merge two sets into one.
 *
 * Key optimizations:
 *   - Path Compression: During findPar(), make every node on the path point
 *     directly to the ultimate root. This flattens the tree structure.
 *   - Union by Rank: Attach the shorter tree under the taller tree to keep
 *     the overall height small.
 *   - Union by Size: Attach the smaller tree under the larger tree.
 *     (You can use EITHER rank or size — both achieve similar performance.)
 *
 * Data members:
 *   - parent[i]: The parent of node i. Initially parent[i] = i (each is its own root).
 *   - rank_[i]:  An upper bound on the height of the subtree rooted at i.
 *                Initially 0. Used in unionByRank.
 *   - size_[i]:  Number of elements in the component rooted at i.
 *                Initially 1. Used in unionBySize.
 */

#include <bits/stdc++.h>
using namespace std;

class DisjointSet {
    vector<int> parent, rank_, size_;

public:
    /*
     * Constructor:
     *   Initialize parent[i] = i (each node is its own parent/root),
     *   rank_[i] = 0 (all trees have height 0 initially),
     *   size_[i] = 1 (each component has 1 element initially).
     *
     *   We use (n + 1) to handle both 0-indexed and 1-indexed nodes.
     */
    DisjointSet(int n) {
        parent.resize(n + 1);
        rank_.resize(n + 1, 0);
        size_.resize(n + 1, 1);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    /*
     * findPar(node) — with Path Compression:
     *   Recursively find the ultimate parent (root) of the given node.
     *
     *   Path Compression: As we recurse back, we set parent[node] to the
     *   root directly. So next time findPar(node) is called, it returns
     *   in O(1). This is what makes DSU nearly O(1) amortized.
     *
     *   Base case: If node == parent[node], this node is the root, return it.
     *   Otherwise: Recurse on parent[node] and compress the path.
     */
    int findPar(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findPar(parent[node]);  // Path compression
    }

    /*
     * unionByRank(u, v):
     *   Merge the sets containing u and v using the rank heuristic.
     *
     *   Steps:
     *   1. Find the ultimate parents (roots) of u and v.
     *   2. If they have the same root, they're already in the same set — do nothing.
     *   3. Attach the tree with smaller rank under the tree with larger rank.
     *      If ranks are equal, pick one as root and increment its rank.
     *
     *   Why rank works: Rank approximates tree height. Keeping the taller tree
     *   as the root prevents the overall tree from getting too tall.
     *
     *   Note: After path compression, rank is no longer the exact height,
     *   but it's still a valid upper bound and the optimization still works.
     */
    void unionByRank(int u, int v) {
        int pu = findPar(u);  // Ultimate parent of u
        int pv = findPar(v);  // Ultimate parent of v

        if (pu == pv) return;  // Already in the same component

        if (rank_[pu] < rank_[pv]) {
            // pu's tree is shorter, attach it under pv
            parent[pu] = pv;
        } else if (rank_[pv] < rank_[pu]) {
            // pv's tree is shorter, attach it under pu
            parent[pv] = pu;
        } else {
            // Same rank — pick either; here we attach pv under pu
            parent[pv] = pu;
            rank_[pu]++;  // Height increases by 1 when merging equal-rank trees
        }
    }

    /*
     * unionBySize(u, v):
     *   Merge the sets containing u and v using the size heuristic.
     *
     *   Steps:
     *   1. Find the ultimate parents (roots) of u and v.
     *   2. If they have the same root, they're already in the same set — do nothing.
     *   3. Attach the smaller component under the larger component.
     *      Update the size of the new root.
     *
     *   Why size works: By always attaching the smaller tree under the larger one,
     *   we keep the tree balanced. The depth of any node is at most O(log n).
     */
    void unionBySize(int u, int v) {
        int pu = findPar(u);  // Ultimate parent of u
        int pv = findPar(v);  // Ultimate parent of v

        if (pu == pv) return;  // Already in the same component

        if (size_[pu] < size_[pv]) {
            // pu has fewer elements, attach under pv
            parent[pu] = pv;
            size_[pv] += size_[pu];  // pv's component grows
        } else {
            // pv has fewer (or equal) elements, attach under pu
            parent[pv] = pu;
            size_[pu] += size_[pv];  // pu's component grows
        }
    }
};

int main() {
    DisjointSet ds(7);

    ds.unionBySize(1, 2);
    ds.unionBySize(2, 3);
    ds.unionBySize(4, 5);
    ds.unionBySize(6, 7);
    ds.unionBySize(5, 6);

    // Check if 3 and 7 are in the same component
    // At this point: {1,2,3} and {4,5,6,7} are separate
    cout << (ds.findPar(3) == ds.findPar(7) ? "Same" : "Different") << endl;  // Different

    // Merge the two components
    ds.unionBySize(3, 7);

    // Now all are in the same component: {1,2,3,4,5,6,7}
    cout << (ds.findPar(3) == ds.findPar(7) ? "Same" : "Different") << endl;  // Same

    return 0;
}
