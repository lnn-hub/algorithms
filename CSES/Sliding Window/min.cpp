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
        t.assign(2*n, INF);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i--) {
            t[i] = min(t[i << 1], t[i << 1 | 1]);
        }
    }
    ll query(int l, int r) {
        ll mn = INF;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) mn = min(mn, t[l++]);
            if (!(r & 1)) mn = min(mn, t[r--]);
            l >>=
        }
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
        arr[i] = (a*arr[i-1]+b) % c;
    }


    return 0;
}