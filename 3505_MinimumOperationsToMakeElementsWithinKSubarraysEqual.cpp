#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();

        // Step 1: Calculate cost of every window of size x
        vector<long long> cost(n - x + 1);

        multiset<int> low, high;
        long long lowSum = 0, highSum = 0;

        // low contains the smaller half including median
        // high contains the larger half

        auto balance = [&]() {
            while (low.size() > high.size() + 1) {
                int val = *low.rbegin();

                low.erase(prev(low.end()));
                lowSum -= val;

                high.insert(val);
                highSum += val;
            }

            while (low.size() < high.size()) {
                int val = *high.begin();

                high.erase(high.begin());
                highSum -= val;

                low.insert(val);
                lowSum += val;
            }
        };

        auto add = [&](int val) {
            if (low.empty() || val <= *low.rbegin()) {
                low.insert(val);
                lowSum += val;
            } else {
                high.insert(val);
                highSum += val;
            }

            balance();
        };

        auto remove = [&](int val) {
            auto it = low.find(val);

            if (it != low.end()) {
                low.erase(it);
                lowSum -= val;
            } else {
                it = high.find(val);
                high.erase(it);
                highSum -= val;
            }

            balance();
        };

        for (int i = 0; i < n; i++) {
            add(nums[i]);

            if (i >= x) {
                remove(nums[i - x]);
            }

            if (i >= x - 1) {
                int median = *low.rbegin();

                // Minimum operations to make window equal
                long long leftCost =
                    1LL * median * low.size() - lowSum;

                long long rightCost =
                    highSum - 1LL * median * high.size();

                cost[i - x + 1] = leftCost + rightCost;
            }
        }

        // Step 2: DP
        // dp[i][j] = minimum cost using first i elements
        // and choosing exactly j non-overlapping windows

        const long long INF = 1e18;

        vector<vector<long long>> dp(
            n + 1, vector<long long>(k + 1, INF)
        );

        dp[0][0] = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= k; j++) {

                // Option 1: Skip current index
                dp[i + 1][j] = min(dp[i + 1][j], dp[i][j]);

                // Option 2: Choose window starting at i
                if (j < k && i + x <= n) {
                    dp[i + x][j + 1] = min(
                        dp[i + x][j + 1],
                        dp[i][j] + cost[i]
                    );
                }
            }
        }

        return dp[n][k];
    }
};
