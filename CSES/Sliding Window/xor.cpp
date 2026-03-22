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
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = t[i << 1] | t[i << 1 | 1];
        }
    }
    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) res |= t[l++];
            if (!(r & 1)) res |= t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

signed main() {
    boost;

    int n, k;
    cin >> n >> k;

    int x, a, b, c;
    cin >> x >> a >> b >> c;

    vector<ll> arr(n);
    arr[0] = x;
    for (int i = 1; i < n; i ++) {
        arr[i] = (a * arr[i-1] + b) % c;
    }

    Tree st;
    st.init(n);
    st.build(arr);
    int l = 0, r = k-1;
    ll result = 0;

    while (r < n) {
        result ^= st.query(l,r);
        l++; r++;
    }

    cout << result << '\n';
    return 0;
}