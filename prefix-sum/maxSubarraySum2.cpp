#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;
    vector<int> nums(n);
    for (int &i : nums) cin >> i;

    vector<ll> pref(n+1);
    pref[0] = 0;

    for (int i = 1; i <= n; i ++) {
        pref[i] = pref[i-1] + nums[i-1];
    }

    ll ans = LLONG_MIN;
    deque<ll> dq;

    for (int i = 1; i <= n; i ++) {
        if (i - a >= 0) {
            int idx = i - a;

            while (!dq.empty() && pref[dq.back()] >= pref[idx]) {
                dq.pop_back();
            }
            dq.push_back(idx);
        } 

        while (!dq.empty() && dq.front() < i - b) {
            dq.pop_front();
        }

        if (!dq.empty()) {
            ans = max(ans, pref[i] - pref[dq.front()]);
        }
    }

    cout << ans;
    return 0;
}
