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

vector<int> nextGreaterElements(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n,-1);
    stack<int> st;

    for (int i = 0; i < n*2; i ++) {
        int it = i % n;

        while (!st.empty() && nums[st.top()] < nums[it]) {
            ans[st.top()] = nums[it];
            st.pop();
        }
        st.push(it);
    }
    return ans;
}

signed main() {
    boost;

    vector<int> arr1 = {1,2,1};
    vector<int> arr2 = {1,2,3,4,3};

    vector<int> a = nextGreaterElements(arr1);
    vector<int> b = nextGreaterElements(arr2);

    for (int i = 0; i < a.size(); i ++) cout << a[i] << ' ';
    cout << '\n';
    for (int i = 0; i < b.size(); i ++) cout << b[i] << ' ';
    cout << '\n';
    return 0;
}

