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

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

struct Tree {
    ll n;
    vector<ll> t;

    void init(ll n_) {
        n = n_;
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        ll temp = 0;
        for (int i = n-1; i > 0; i --) {
            ll mn = min(t[i << 1], t[i << 1 | 1]);
            ll mx = max(t[i << 1], t[i << 1 | 1]);
            bool ok = true;

            for (int j = 0; j <= mx; j ++) {
                if (j == mn) continue;
                if (j < mn) {
                    t[i] = 0;
                    ok = false;
                    break;
                }
                if (j < mx) {
                    t[i] = j;
                    ok = false;
                    break;
                }
            }
            if (ok) t[i] = ++mx;
        }
    }
    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) {
                if (0 < t[l]) {
                    res = 0;
                } else if (t[l] == 0) {
                    res += 1; 
                }
            }
        }
        
    }
};


signed main() {
    boost;

    ll n, k; 
    cin >> n >> k;

    vector<ll> arr(n);
    for (auto &i : arr) cin >> i;

    return 0;
}