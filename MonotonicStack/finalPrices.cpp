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

vector<int> finalPrices(vector<int>& prices) {
    vector<int> ans = prices;
    stack<int> st;

    for (int i = 0; i < prices.size(); i ++) {
        while (!st.empty() && prices[st.top()] >= prices[i]) {
            ans[st.top()] = (prices[st.top()] - prices[i]);
            st.pop();
        }
        st.push(i);
    }
    return ans;
}


signed main() {
    boost;

    // vector<int> arr1 = {3,1,2,4};
    // vector<int> arr2 = {11,81,94,43,3};

    // cout << finalPrices(arr1) << ' ';
    // cout << finalPrices(arr2) << ' ';
    return 0;
}

