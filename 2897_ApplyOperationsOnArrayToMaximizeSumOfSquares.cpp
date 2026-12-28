#include<bits/stdc++.h>
using namespace std;

//Q 20 [28/12/2026] Bit Manipulation

class Solution {
public:
    int MOD = 1e9+7;
    int maxSum(vector<int>& nums, int k) {
        
        vector<int> count(32, 0);

        for(int &num : nums){
            for(int b=0; b<32; b++){
                if(num & (1 << b)){ //found a '1' in this position b
                    count[b]++;
                }
            }
        }

        long long ans = 0;

        while(k--){
            long long curr = 0;

            for(int b=0; b<32; b++){
                if(count[b] > 0){
                    count[b]--;
                    curr = (curr | (1 << b)); //assign 1 in position b
                }
            }
            ans = (ans + (curr * curr)) % MOD;
        }
        return ans;
    }
};