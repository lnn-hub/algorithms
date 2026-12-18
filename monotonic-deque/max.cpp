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

vector<int> maxSlidingWindow(vector<int>& a, int k) {
    int n = a.size();
    vector<int> ans;
    deque<int> dq;

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && a[dq.back()] < a[i]) 
            dq.pop_back();
        dq.push_back(i);

        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        if (i >= k-1) ans.push_back(a[dq.front()]);
    }

    return ans;
}

signed main() {
    boost;

    vector<int> a = {1,3,-1,-3,5,3,6,7};
    int k = 3;

    return 0;
}

