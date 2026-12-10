#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        int m = s.length();
        int n = sub.length();

        unordered_map<char, unordered_set<char>> mp;

        for (auto& val : mappings) {
            char from = val[0];
            char to = val[1];

            mp[from].insert(to);
        }

        for (int i = 0; i <= m - n; i++) {
            bool found = true;

            for (int j = 0; j < n; j++) {
                char ch1 = sub[j];
                char ch2 = s[i + j];

                if (ch1 != ch2 && !mp[ch1].count(ch2)) {
                    found = false;
                    break;
                }
            }

            if (found)
                return true;
        }

        return false;
    }
};

int main() {
    Solution obj;

    string s = "fool3e7bar";
    string sub = "leet";
    vector<vector<char>> mappings = {
        {'e', '3'},
        {'t', '7'},
        {'t', '8'}
    };

    cout << obj.matchReplacement(s, sub, mappings);
    return 0;
}
