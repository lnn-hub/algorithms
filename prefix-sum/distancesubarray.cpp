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

    ll n, k; cin >> n >> k;
    vector<ll> arr(n);
    for (ll &i : arr) cin >> i;

    ll cnt = 0;
    ll j = 0;
    unordered_map<ll,ll> mp;

    for (ll i = 0; i < n; i ++) {
        mp[arr[i]]++;

        while (mp.size() > k) {
            mp[arr[j]]--;
            if (mp[arr[j]] == 0) {
                mp.erase(arr[j]);
            }
            j++;
        }
        cnt += (i - j + 1);
    }

    cout << cnt;
    return 0;
}
