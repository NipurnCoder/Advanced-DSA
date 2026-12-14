#include<bits/stdc++.h>
using namespace std;

//Q-6 [14/12/2026]

class Solution {
public:
    int pyramid (vector<vector<int>> grid){    //DP on Grid

        int r = grid.size();
        int c = grid[0].size();
        int result = 0;

        for(int i=1; i<r; i++){
            for(int j=1; j<c-1; j++){

                if(grid[i][j] && grid[i-1][j]){ //apex & up-cell = 1

                    //height = min(ht of left up-cell, ht of right up-cell) + apex ht
                    grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1;
                    
                    result += grid[i][j] - 1; //No. of Pyramid = ht-1
                }
            }
        }
        return result;        
    }

    int countPyramids(vector<vector<int>>& grid) {
        
        int result = pyramid(grid);

        reverse(begin(grid), end(grid)); //for Inverted Pyramid

        result += pyramid(grid);

        return result;
    }
};