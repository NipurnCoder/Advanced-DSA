#include<bits/stdc++.h>
using namespace std;

//Q7 [16/12/2026]

class Solution {
public:
    int n;
    vector<vector<int>> memo; //Recusion + memo

    int find(int st, int target, vector<int>& nums){

        int j = lower_bound(begin(nums) + st, end(nums), target) - begin(nums);
    
        return (j<n && nums[j] == target)  ? j : -1;
    }

    int solve(int i, int inc, vector<int>& nums){

        if(memo[i][inc] != -1)
            return memo[i][inc];

        int curr = nums[i] + inc; // inc = 0/1
        int len = 1;

        // 1st Option: find(curr+1)
        int j = find(i+1, curr+1, nums);

        if(j != -1)
            len = max(len, 1 + solve(j, 0, nums));

        // 2nd Option: find(curr) then inc by 1
        j = find(i+1, curr, nums);

        if(j != -1)
            len = max(len, 1 + solve(j, 1, nums));    
        
        return memo[i][inc] = len;
    }

    int maxSelectedElements(vector<int>& nums) {

        n = nums.size();
        sort(begin(nums), end(nums));

        memo.assign(n+1, vector<int>(2, -1));

        int ans = 1;

        for(int i=0; i<n; i++){
            ans = max({ans, solve(i, 0, nums), solve(i, 1, nums)});
        }    
        return ans;
    }
};