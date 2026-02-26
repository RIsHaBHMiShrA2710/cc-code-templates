#include <bits/stdc++.h>
using namespace std;

class DisjointSet {
    vector<int> parent, rank_, size_;

public:
    DisjointSet(int n) {
        parent.resize(n + 1);
        rank_.resize(n + 1, 0);
        size_.resize(n + 1, 1);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    int findPar(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findPar(parent[node]);
    }

    void unionByRank(int u, int v) {
        int pu = findPar(u);
        int pv = findPar(v);
        if (pu == pv) return;
        if (rank_[pu] < rank_[pv]) {
            parent[pu] = pv;
        } else if (rank_[pv] < rank_[pu]) {
            parent[pv] = pu;
        } else {
            parent[pv] = pu;
            rank_[pu]++;
        }
    }

    void unionBySize(int u, int v) {
        int pu = findPar(u);
        int pv = findPar(v);
        if (pu == pv) return;
        if (size_[pu] < size_[pv]) {
            parent[pu] = pv;
            size_[pv] += size_[pu];
        } else {
            parent[pv] = pu;
            size_[pu] += size_[pv];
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
    cout << (ds.findPar(3) == ds.findPar(7) ? "Same" : "Different") << endl;
    ds.unionBySize(3, 7);
    cout << (ds.findPar(3) == ds.findPar(7) ? "Same" : "Different") << endl;
    return 0;
}
