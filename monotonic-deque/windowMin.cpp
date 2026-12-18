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

    int k, n; cin >> n >> k;
    int x, a, b, c; cin >> x >> a >> b >> c;

    vector<ll> nums(n);
    nums[0] = x;

    for (int i = 1; i < n; i ++) {
        nums[i] = (a * nums[i-1] + b) % c;
    }

    deque<int> dq;
    ll res = 0;
    for (int i = 0; i < n; i ++) {
        while (!dq.empty() && nums[dq.back()] >= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);

        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        if (i >= k-1) res ^= nums[dq.front()];
    }

    cout << res << en;
    return 0;
}
