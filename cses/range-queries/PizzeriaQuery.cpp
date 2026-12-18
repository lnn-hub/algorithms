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
    int n;
    vector<ll> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n,INF);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = min(t[i<<1], t[i<<1|1]);
        }
    }
    void update(int pos, int val) {
        int p = pos + n;
        t[p] = val;

        for (p >>= 1; p; p >>= 1) {
            t[p] = min(t[p<<1], t[p<<1|1]);
        }
    }
    ll getPos(int l, int r) {
        ll mn = INF;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) mn = min(mn, t[l++]);
            if (!(r & 1)) mn = min(mn, t[r--]);
            l >>= 1; r >>= 1;
        }
        return mn;
    }
};

signed main() {
    boost; 

    ll n, q; 
    cin >> n >> q;

    vector<ll> p(n);
    for (ll& i : p) cin >> i;

    vector<ll> a(n), b(n);
    for (int i = 0; i < n; i ++) {
        a[i]=p[i]-(i+1);
        b[i]=p[i]+(i+1);
    }

    Tree seg1, seg2;
    seg1.init(n);
    seg2.init(n);
    seg1.build(a);
    seg2.build(b);

    while (q--) {
        int condition; cin >> condition;

        if (condition == 1) {
            int k, u; 
            cin >> k >> u; k--;

            seg1.update(k,u - (k+1));
            seg2.update(k,u + (k+1));
        } else if (condition == 2) {
            int k;
            cin >> k; k--;

            ll one = seg1.getPos(0,k) + (k+1);
            ll two = seg2.getPos(k,n-1) - (k+1);
            cout << min(one, two) << '\n';
        }
    }

    return 0;
}