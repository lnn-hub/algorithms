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

const int mod = 1e9 + 7;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<int> arr(n);
    unordered_map<int,ll> mp;
    for (int &i : arr) {
        cin >> i;
        mp[i]++;
    }

    ll ans = 1;
    for (auto &p : mp) {
        ans = (ans * (p.second + 1)) % mod;
    }
    cout << (ans-1) % mod;
    return 0;
}
