#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define pp pop_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int MID = 1e5 + 7;

int longestSubarray(vector<int>& a, int limit) {
    int ans = 0;
    int l = 0;
    deque<ll> mx, mn;

    for (int i = 0; i < (int)a.size(); i ++) {
        while (!mx.empty() && mx.back() < a[i]) 
            mx.pp();
        mx.pb(a[i]);

        while (!mn.empty() && mn.back() > a[i]) 
            mn.pp();
        mn.pb(a[i]);

        while (mx.front() - mn.front() > limit) {
            if (mx.front() == a[l]) mx.pop_front();
            if (mn.front() == a[l]) mn.pop_front();
            l++;
        }
        ans = max(ans, i - l + 1);
    }
    return ans;
}

signed main() {
    boost;

    vector<int>nums = {8,2,4,7};
    int limit = 4;
    cout << longestSubarray(nums, limit) << '\n';
    return 0;
}