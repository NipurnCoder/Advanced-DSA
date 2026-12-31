#include<bits/stdc++.h>
using namespace std;

//Q 23 [31/12/2026]

class Solution {
public:
    int longestValidParentheses(string s) {
        
        int open = 0;
        int close = 0;

        int ans = 0;

    //Left to right
        for(int i=0; i<s.size(); i++){
            if(s[i] == '('){
                open++;
            }
            else{
                close++;
            }

            if(close == open){
                ans = max(ans, close + open);
            }
            else if(close > open){
                open = close = 0;
            }
        }

    //Right to left
        open = 0;
        close = 0;

        for(int i=s.size()-1; i>=0; i--){
            if(s[i] == ')') close++;
            
            else open++;

            if(close == open){
                ans = max(ans, open + close);
            }
            else if(close < open){
                close = open = 0;
            }
        }
        return ans;
    }
};