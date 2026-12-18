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

    int n, x; 
    cin >> n >> x;
    vector<long long > arr(n);
    for (auto &i : arr) cin >> i;

    long long pref = 0;
    unordered_map<long long, long long> mp;
    mp[0] = 1;
    
    long long ans = 0;
    for (int i = 0; i < n; i ++) {
        pref += arr[i];

        if (mp.count(pref - x)) {
            ans += mp[pref - x];
        }

        mp[pref]++;
    }
    cout << ans;
    return 0;
}
