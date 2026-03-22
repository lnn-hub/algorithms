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

const int MID = 1e5 + 7;

int longestSubarray(vector<int>& a, int limit) {
    deque<int> mx, mn;
    int ans = 0;
    int l = 0;

    for (int r = 0; r < (int)a.size(); r ++) {
        while (!mx.empty() && a[r] > mx.back()) 
            mx.pop_back();
        mx.push_back(a[r]);

        while (!mn.empty() && a[r] < mn.back()) 
            mn.pop_back();
        mn.push_back(a[r]);

        while (mx.front() - mn.front() > limit) {
            if (mx.front() == a[l]) mx.pop_front();
            if (mn.front() == a[l]) mn.pop_front();
            l++;
        }

        ans = max(ans, r - l + 1);
    }
    return ans;
}

signed main() {
    boost;

    vector<int> a = {8,2,4,7}; 
    int limit = 4;

    cout << longestSubarray(a, limit) << '\n';
    return 0;
}

