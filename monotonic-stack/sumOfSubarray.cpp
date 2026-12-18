#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        vector<int> leftMin(n), leftMax(n), rightMin(n), rightMax(n);
        stack<int> st;

        for (int i = 0; i < n; i ++) {
            while (!st.empty() && nums[st.top()] > nums[i]) {
                st.pop();
            }
            leftMin[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n-1; i >= 0; i --) {
            while (!st.empty() && nums[st.top()] >= nums[i]) {
                st.pop();
            }
            rightMin[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = 0; i < n; i ++) {
            while (!st.empty() && nums[st.top()] < nums[i]) {
                st.pop();
            }
            leftMax[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n-1; i >= 0; i --) {
            while (!st.empty() && nums[st.top()] <= nums[i]) {
                st.pop();
            }
            rightMax[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long ans = 0;
        for (int i = 0; i < n; i ++) {
            long long minleftcount = i - leftMin[i];
            long long minrightcount = rightMin[i] - i;

            long long maxleftcount = i - leftMax[i];
            long long maxrightcount = rightMax[i] - i;

            long long mn = minleftcount * minrightcount * 1LL * nums[i];
            long long mx = maxleftcount * maxrightcount * 1LL * nums[i];
            ans += (mx - mn);
        }
        return ans;
    }
};
int main() {
    Solution sol;

    vector<int> nums;

    nums = {1, 2, 3};
    cout << sol.subArrayRanges(nums) << endl;

    nums = {4,-2,-3,4,1};
    cout << sol.subArrayRanges(nums) << endl;

    return 0;
}