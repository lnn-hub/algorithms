#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

struct SegmentTree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n, 0);
    }
    void update(int pos, ll val) {
        int p = pos + n;
        t[p] = val;
        for(p >>= 1; p; p >>= 1)
            t[p] = t[p<<1] + t[p<<1|1];
    }
    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;
        while(l <= r) {
            if(l & 1) res += t[l++];
            if(!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

void solve() {
    int n,q;
    cin >> n >> q;

    SegmentTree st;
    st.init(n);

    while(q--) {
        int type; int x,y;
        cin >> type >> x >> y;
        if(type == 1) {
            x--; 
            st.update(x,y);
        } else {
            x--; y--; 
            cout << st.query(x,y) << '\n';
        }
    }
}

int main() {
    boost;
    int T;
    cin >> T;
    while(T--) solve();
}