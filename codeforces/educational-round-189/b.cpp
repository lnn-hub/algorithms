#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998294353;

ll get_f(ll k) {
    if (k < 0) return -1;
    ll res = k % 4;
    if (res == 0) return k;
    if (res == 1) return 1;
    if (res == 2) return k + 1;
    return 0;
}

void solve() {
    ll n, x;
    cin >> n >> x;

    map<ll, ll> left_counts;
    for (int r = 0; r < 4; ++r) {
        ll start = r;
        if (start < x) {
            ll count = (x - 1 - start) / 4 + 1;
            for (ll i : {start, start + 4 * (count - 1)}) {
                if (i < x && i >= 0) {
                    left_counts[get_f(i)] = (left_counts[get_f(i)] + ((i == start && count > 2) ? 1 : 0)) % MOD;
                }
            }
            if (count <= 2) {
                for (ll k = 0; k < count; ++k) {
                    ll val = get_f(start + 4 * k);
                    left_counts[val] = (left_counts[val] + 1) % MOD;
                }
            } else {
                left_counts[get_f(start)] = (left_counts[get_f(start)] + 1) % MOD;
                left_counts[get_f(start + 4)] = (left_counts[get_f(start + 4)] + (count - 2)) % MOD;
                left_counts[get_f(start + 4 * (count - 1))] = (left_counts[get_f(start + 4 * (count - 1))] + 1) % MOD;
            }
        }
    }
}