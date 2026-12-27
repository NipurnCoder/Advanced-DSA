#include<bits/stdc++.h>
using namespace std;

//Q 19 [27/12/2026]

class Solution {
public:
    using ll = long long;
    const int MOD = 1e9+7;

    vector<vector<ll>> comb;

    // Count reorderings that generate the same BST
    ll solve(vector<int>& nums) {
        int n = nums.size();

        // Base case: empty or single-node subtree
        if (n <= 2) return 1;

        vector<int> left, right;
        int root = nums[0];

        // Divide elements according to the BST property
        for (int i=1; i<n; i++) {
            if (nums[i] < root)
                left.push_back(nums[i]);
            else
                right.push_back(nums[i]);
        }

        // Interleave left and right subtree elements
        // while preserving their relative orders
        ll ways = comb[n - 1][left.size()];

        // Multiply by the valid arrangements of each subtree
        ways = ways * solve(left) % MOD;
        ways = ways * solve(right) % MOD;

        return ways;
    }

    int numOfWays(vector<int>& nums) {
        int n = nums.size();

        // Precompute binomial coefficients C(n, r)
        comb.assign(n + 1, vector<ll>(n + 1, 0));

        for (int i=0; i<=n; i++) {
            comb[i][0] = comb[i][i] = 1;

            for (int j=1; j<i; j++) {
                comb[i][j] = (comb[i-1][j-1] + comb[i-1][j]) % MOD;
            }
        }

        // Subtract 1 because the original ordering is excluded
        return (solve(nums) - 1 + MOD) % MOD;
    }
};
