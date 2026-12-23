#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    typedef long long ll;

    long long appealSum(string s) {
        
        int n = s.size();
        vector<int> last(26, -1);   //can use map also

        ll result = 0;

        for(int i=0; i<n; i++){     
            int ch = s[i] - 'a';

            int leftSt = i - last[ch]; //last appearence
            int rightEnd = n - i;

            result += 1LL * leftSt * rightEnd;

            last[ch] = i;
        }
        return result;
    }
};

//Contribution of a char in how many substrings