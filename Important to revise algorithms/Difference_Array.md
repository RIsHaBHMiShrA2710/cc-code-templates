# Difference Array Technique

The **Difference Array** is a powerful technique used to process a large number of **Range Update Queries** efficiently, typically changing $O(N)$ per query to **$O(1)$** per query. Instead of updating every element in the range $[L, R]$, we make just two updates in an auxiliary "difference" array, and then recover the final array using a prefix operation.

---

## 1. The Standard (Additive) Difference Array

### What type of questions use this?
- "Add a value `V` to all elements from index `L` to index `R`."
- Examples: 
  - *Flight Bookings:* Add `X` passengers from flight `i` to `j`.
  - *Car Pooling:* Add `X` passengers picking up at location `i` and dropping off at `j` (here $R = j-1$).

### How it works
Let's say we have an array `arr` initialized to 0. We want to add `val` to range `[L, R]`.
Instead of looping from `L` to `R`, we create a `diff` array of size `N + 1`:
1. `diff[L] += val` (Start adding `val` from index `L` onwards).
2. `diff[R + 1] -= val` (Stop adding `val` after index `R`).

After all updates are done, we compute the **prefix sum** of the `diff` array to get the final values!

### Example Code (C++)
```cpp
vector<int> getFinalArray(int n, vector<vector<int>>& queries) {
    vector<int> diff(n + 1, 0);
    
    // Process all range update queries in O(1) each
    for (auto& q : queries) {
        int L = q[0], R = q[1], val = q[2];
        diff[L] += val;
        diff[R + 1] -= val;
    }
    
    // Recover original array using prefix sum in O(n)
    vector<int> final_arr(n);
    int current_sum = 0;
    for (int i = 0; i < n; i++) {
        current_sum += diff[i];
        final_arr[i] = current_sum;
    }
    
    return final_arr;
}
```

---

## 2. Advanced: Multiplicative Difference Array with Step Size
### Using LeetCode 3655: XOR After Range Multiplication Queries II

In this problem, we are given queries `[l, r, k, v]`. We must multiply `nums[idx]` by `v` starting from `idx = l` and stepping by `k` (`idx += k`), as long as `idx <= r`. Finally, return the XOR of all array elements.

Because constraints are $N, Q \le 10^5$, looping over every index for every query will cause Time Limit Exceeded (TLE). We must optimize using a mix of **Square Root Decomposition** and the **Difference Array**.

### The Concept
1. **Large Steps ($k \ge \sqrt{N}$):** 
   If the step size `k` is very large, the number of jumps in the array is very small (at most $\sqrt{N}$). We can just brute-force these queries directly.
2. **Small Steps ($k < \sqrt{N}$):**
   If `k` is small, we group queries by `k`. For a fixed `k`, the updates happen exactly like a standard difference array, but instead of step size `1`, we are jumping by `k`. And instead of addition, we use multiplication.

### The Multiplicative Update Array
For a fixed `k`:
We create a multiplier array `diff` initialized to 1.
When a query `[l, r, val]` arrives:
1. `diff[l] = (diff[l] * val) % MOD` (Start multiplying by `val` at index `l`).
2. We find the index where the multiplication should stop: `next_idx = l + ((r - l) / k + 1) * k`.
3. If `next_idx < N`, we want to **undo** the multiplication. We do this by multiplying by the **Modular Inverse** of `val`.
   `diff[next_idx] = (diff[next_idx] * modInverse(val)) % MOD`

### Recovering the Prefix Product (with step k)
Instead of `current = current * diff[i]`, we sweep across the array, but a value at `i` passes its multiplier to `i + k`:
```cpp
for (int i = 0; i < n - k; i++) {
    diff[i + k] = (1LL * diff[i + k] * diff[i]) % MOD;
}
```
Finally, we apply these accumulated multipliers to the original `nums` array.

### Summary
The Difference Array is not limited to addition. It represents the **boundary of change**!
- Boundary starts: Apply the operation (Add `V`, Multiply `V`).
- Boundary ends: Apply the **inverse** operation (Subtract `V`, Multiply `Inverse(V)`).
- When combined with Step Sizes (`k`), you just pass the accumulated changes to `i + k` instead of `i + 1`. This provides incredible $O(1)$ query updates for very complex pattern operations!
