#include<bits/stdc++.h>
using namespace std;

//Q 21 [29/12/2026]

class Solution {
public:
    int n;
    unordered_set<string> st;
    int maxLen;

    void solve(string& s, int i, string& curr, int count) {

        // Invalid parentheses
        if(count < 0) return;

        // End of string
        if(i == n) {

            if(count == 0) {

                // Found a longer valid string
                if(curr.length() > maxLen) {
                    maxLen = curr.length();
                    st.clear();
                }

                // Store all valid strings with maximum length
                if(curr.length() == maxLen) {
                    st.insert(curr);
                }
            }
            return;
        }

        // Alphabet / normal character
        if(s[i] != '(' && s[i] != ')') {

            curr.push_back(s[i]);

            solve(s, i + 1, curr, count);

            curr.pop_back();

            return;
        }

        // Option 1: Keep current parenthesis
        curr.push_back(s[i]);

        solve(s, i + 1, curr, count + (s[i] == '(' ? 1 : -1));

        curr.pop_back();

        // Option 2: Remove current parenthesis
        solve(s, i + 1, curr, count);
    }

    vector<string> removeInvalidParentheses(string s) {

        n = s.size();

        st.clear();
        maxLen = 0;

        string curr = "";

        solve(s, 0, curr, 0);

        return vector<string>(st.begin(), st.end());
    }
};