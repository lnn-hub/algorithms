#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int mod = 1e9 + 7;

vector<int> dailyTemperatures(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n);
    stack<int> st;

    for (int i = 0; i < n; i ++) {
        while (!st.empty() && nums[st.top()] < nums[i]) {
            ans[st.top()] = i - st.top();
            st.pop();
        }
        st.push(i);
    }
    return ans;
}

signed main() {
    boost;

    vector<int> arr1 = {73,74,75,71,69,72,76,73};
    vector<int> arr2 = {30,40,50,60};

    vector<int> a = dailyTemperatures(arr1);
    vector<int> b = dailyTemperatures(arr2);

    for (int i = 0; i < a.size(); i ++) cout << a[i] << ' ';
    cout << '\n';
    for (int i = 0; i < b.size(); i ++) cout << b[i] << ' ';
    cout << '\n';
    return 0;
}

