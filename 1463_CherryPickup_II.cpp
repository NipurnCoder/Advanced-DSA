#include<bits/stdc++.h>
using namespace std;

//Q 25 [2/1/2026]

class Solution {
public:
    int helper(int i, int j1, int j2, int m, int n, vector<vector<int>>& grid, vector<vector<vector<int>>>& dp) {

        // Invalid Columns
        if(j1<0 or j2<0 or j1>=n or j2>=n) return -1e9;

        // Last row
        if(i == m-1) {
            if(j1 == j2){
                return grid[i][j1];
            }
            else{
                return grid[i][j1] + grid[i][j2];
            }    
        }

        // Already Calculated
        if(dp[i][j1][j2] != -1) return dp[i][j1][j2]; 

        int ans = 0;

        // Collect Cherries from Current Row
        if(j1 == j2) {
            ans += grid[i][j1];
        }
        else{
            ans += grid[i][j1] + grid[i][j2];
        }    

        int curAns = 0;

        // 9 possible ways
        for(int a=-1; a<=1; a++){
            int currJ1 = a + j1;

            for(int b=-1; b<=1; b++){
                int curJ2 = b + j2;

                curAns = max(curAns, helper(i+1, j1+a, j2+b, m, n, grid, dp));
            }
        }
        
        dp[i][j1][j2] = ans + curAns;
        return dp[i][j1][j2];
    }

    int cherryPickup(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<vector<int>>> dp(m, vector<vector<int>> (n, vector<int> (n, -1)));
        return helper(0, 0, n-1, m, n, grid, dp);
    }
};