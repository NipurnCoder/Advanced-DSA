#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {

        int n = nums.size();

        deque<int> dq;  // Stores indices in non-increasing order

        long long cost = 0;
        long long ans = 0;

        int j = n-1;

        for(int i=n-1; i>=0; i--) {

            // Merge smaller elements into the current element
            while(!dq.empty() && nums[dq.back()] < nums[i]) {

                int l = dq.back();
                dq.pop_back();

                int r = dq.empty() ? j+1 : dq.back();

                // Calculate extra operations required
                cost += 1LL * (r-l) * (nums[i] - nums[l]);
            }

            dq.push_back(i);

            // Shrink the window if operations exceed k
            while(cost > k) {

                cost -= nums[dq.front()] - nums[j];

                if(dq.front() == j) {
                    dq.pop_front();
                }

                j--;
            }

            // Count all valid subarrays ending at j
            ans += j-i+1;
        }

        return ans;
    }
};