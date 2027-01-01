#include<bits/stdc++.h>
using namespace std;

//Q 24 [1/1/2027]

class Solution {
public:
    int n, m;

    bool helper(int i, int j, int count, vector<vector<char>>& grid, vector<vector<vector<int>>>& dp){

    //Add curr cell
        count += (grid[i][j] == '(') ? 1 : -1; 

    //Base Case
        if(count < 0) return false;

        if(i == n-1 && j == m-1) return count == 0;

        if(dp[i][j][count] != -1) return dp[i][j][count];

        //move right
        if(i+1 < n){
            if(helper(i+1, j, count, grid, dp)) 
                return dp[i][j][count] = true;
        }

        //move down
        if(j+1 < m){
            if(helper(i, j+1, count, grid, dp)) 
                return dp[i][j][count] = true;
        }

        return dp[i][j][count] = false;
    }

    bool hasValidPath(vector<vector<char>>& grid) {

        n = grid.size();
        m = grid[0].size();

        vector<vector<vector<int>>> dp(n, vector<vector<int>> (m, vector<int> (m+n, -1)));
    
    //check even path length
        if((m+n-1) % 2 == 1) return false;

        if(grid[0][0] == ')' || grid[n-1][m-1] == '(') return false;

        return helper(0, 0, 0, grid, dp);
    }
};