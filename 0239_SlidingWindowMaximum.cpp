#include<iostream>
#include<vector>
#include<deque>
using namespace std;

/*
    LeetCode 239: Sliding Window Maximum

    Approach: Monotonic Deque (Decreasing Order)

    Key Concepts:
    1. Deque stores indices instead of actual values.
    2. Build a decreasing deque for the first K elements.
    3. dq.front() contains the index of the maximum element.
    4. Remove expired indices from the front:
       dq.front() <= i-k
    5. Remove smaller or equal elements from the back:
       nums[dq.back()] <= nums[i]
    6. Push the current index into the deque.
    7. Store the previous window's maximum before updating.
    8. Add the last window's maximum separately.

    Why Monotonic Deque?
    - Maintains elements in decreasing order.
    - Front gives maximum in O(1).
    - Each index is inserted and removed at most once.

    Time Complexity: O(N)
    Space Complexity: O(K)

    Important Note:
    Store indices to identify elements outside the
    current sliding window.

    Pattern: Sliding Window + Monotonic Deque
*/

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {

        deque<int> dq;       // Stores indices in decreasing order of values
        vector<int> res;     // Stores maximum of each window

        // Step 1: Build deque for the first window of size K
        for(int i = 0; i < k; i++) {

            // Remove smaller or equal elements from the back
            // because the current element is greater and appears later
            while(dq.size() > 0 && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            // Insert current index into deque
            dq.push_back(i);
        }

        // Step 2: Process the remaining sliding windows
        for(int i = k; i < nums.size(); i++) {

            // Front contains the maximum of the previous window
            res.push_back(nums[dq.front()]);

            // Remove indices that are outside the current window
            while(dq.size() > 0 && dq.front() <= i-k) {
                dq.pop_front();
            }

            // Remove smaller or equal elements from the back
            // They cannot become maximum while the current element exists
            while(dq.size() > 0 && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            // Insert current index into deque
            dq.push_back(i);
        }

        // Step 3: Add maximum of the last window
        res.push_back(nums[dq.front()]);

        return res;
    }
};

int main() {

    Solution sol;
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;

    vector<int> ans = sol.maxSlidingWindow(nums, k);

    for(int x : ans) {
        cout << x << " ";
    }

    return 0;
}
