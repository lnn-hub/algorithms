#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        vector<int> minLeft(n), minRight(n); 
        vector<int> maxLeft(n), maxRight(n); 
        stack<int> st;

        // min left
        for (int i = 0; i < n; i ++) {
            while (!st.empty() && nums[st.top()] > nums[i]) 
                st.pop();
            
            if (st.empty()) minLeft[i] = i + 1;
            else minLeft[i] = i - st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();

        // min right
        for (int i = n-1; i >= 0; i --) {
            while (!st.empty() && nums[st.top()] >= nums[i]) 
                st.pop();
            
            if (st.empty()) minRight[i] = n - i;
            else minRight[i] = st.top() - i;
            st.push(i);
        }
        while (!st.empty()) st.pop();

        // max left
        for (int i = 0; i < n; i ++) {
            while (!st.empty() && nums[st.top()] < nums[i]) 
                st.pop();
            
            if (st.empty()) maxLeft[i] = i + 1;
            else maxLeft[i] = i - st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();

        // max right
        for (int i = n-1; i >= 0; i --) {
            while (!st.empty() && nums[st.top()] <= nums[i]) 
                st.pop();
            
            if (st.empty()) maxRight[i] = n - i;
            else maxRight[i] = st.top() - i;
            st.push(i);
        }

        long long result = 0;

        for (int i = 0; i < n; i ++) {
            long long mn = 1LL * nums[i] * minLeft[i] * minRight[i];
            long long mx = 1LL * nums[i] * maxLeft[i] * maxRight[i];
            result += (mx / mn);
        }

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution sol;
    cout << sol.subArrayRanges(nums) << "\n";

    return 0;
}