#include <bits/stdc++.h>
#include <numeric>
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

const ll INF = (ll)4e18;

struct Tree {
    ll n;
    vector<ll> t;

    void init(ll n_) {
        n = n_;
        t.assign(2 * n, INF);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i++) {
            t[n + i] = a[i];
        }
        for (int i = n - 1; i > 0; i--) {
            t[i] = min(t[i << 1], t[i << 1 | 1]);
        }
    }

    ll query(ll l, ll r) {
        l--, r--;   // 1-index -> 0-index
        ll mn = INF;
        l += n, r += n;

        while (l <= r) {
            if (l & 1) mn = min(mn, t[l++]);
            if (!(r & 1)) mn = min(mn, t[r--]);
            l >>= 1;
            r >>= 1;
        }
        return mn;
    }
};

void solve() {
    ll n;
    cin >> n;

    vector<ll> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    Tree st;
    st.init(n);
    st.build(arr);

    ll ans = 0;

    for (ll l = 1; l <= n; l++) {
        vector<ll> cur;
        for (ll r = l; r <= n; r++) {
            cur.pb(arr[r - 1]);

            ll mn = st.query(l, r);

            vector<ll> temp = cur;
            sort(all(temp));

            ll len = r - l + 1;
            ll med_pos = (len + 1) / 2;  
            ll med = temp[med_pos - 1];

            ans = max(ans, med - mn);
        }
    }

    cout << "x" << ans << '\n';
}

signed main() {
    boost;

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}