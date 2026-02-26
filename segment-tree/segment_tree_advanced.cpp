#include <bits/stdc++.h>
using namespace std;

class SegmentTreeLazy {
    vector<int> seg, lazy;
    int n;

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

    void pushDown(int ind, int low, int high) {
        if (lazy[ind] != 0) {
            int mid = (low + high) / 2;
            seg[2 * ind + 1] += lazy[ind] * (mid - low + 1);
            seg[2 * ind + 2] += lazy[ind] * (high - mid);
            lazy[2 * ind + 1] += lazy[ind];
            lazy[2 * ind + 2] += lazy[ind];
            lazy[ind] = 0;
        }
    }

    void update(int ind, int low, int high, int l, int r, int val) {
        if (r < low || high < l) return;
        if (l <= low && high <= r) {
            seg[ind] += val * (high - low + 1);
            lazy[ind] += val;
            return;
        }
        pushDown(ind, low, high);
        int mid = (low + high) / 2;
        update(2 * ind + 1, low, mid, l, r, val);
        update(2 * ind + 2, mid + 1, high, l, r, val);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }

    int query(int ind, int low, int high, int l, int r) {
        if (r < low || high < l) return 0;
        if (l <= low && high <= r) return seg[ind];
        pushDown(ind, low, high);
        int mid = (low + high) / 2;
        int left = query(2 * ind + 1, low, mid, l, r);
        int right = query(2 * ind + 2, mid + 1, high, l, r);
        return left + right;
    }

public:
    SegmentTreeLazy(vector<int>& arr) {
        n = arr.size();
        seg.resize(4 * n, 0);
        lazy.resize(4 * n, 0);
        build(0, 0, n - 1, arr);
    }

    void update(int l, int r, int val) {
        update(0, 0, n - 1, l, r, val);
    }

    int query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
};

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    SegmentTreeLazy st(arr);
    cout << st.query(1, 3) << endl;
    st.update(1, 3, 10);
    cout << st.query(1, 3) << endl;
    return 0;
}
