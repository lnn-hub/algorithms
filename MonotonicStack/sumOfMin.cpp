#include <bits/stdc++.h>
using namespace std;

const int mod = 1e9 + 7;

class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        vector<long long> left(n), right(n);

        stack<int> st;

        for (int i = 0; i < n; i ++) {
            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n-1; i >= 0; i --) {
            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long ans = 0;
        for (int i = 0; i < n; i ++) {
            int leftCount = i - left[i];
            int rightCount = right[i] - i;

            ans = (ans + (leftCount * rightCount % mod) * arr[i] % mod) % mod;
        }
        return ans;
    }
};

int main() {
    Solution sol;

    vector<int> arr1 = {3, 1, 2, 4};
    cout << sol.sumSubarrayMins(arr1) << endl;

    vector<int> arr2 = {11, 81, 94, 43, 3};
    cout << sol.sumSubarrayMins(arr2) << endl;

    return 0;
}