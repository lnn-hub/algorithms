#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct SegTree {
    int n;
    vector<ll> t;

    void init(int size) {
        n = size;
        t.assign(2*n, LLONG_MAX);
    }

    void build(const vector<ll>& a) {
        for(int i=0;i<n;i++) t[n+i] = a[i];
        for(int i=n-1;i>0;i--) t[i] = min(t[i<<1], t[i<<1|1]);
    }

    ll query(int l,int r) { 
        l += n; r += n;
        ll mn = LLONG_MAX;

        while(l <= r){
            if(l&1) mn = min(mn, t[l++]);
            if(!(r&1)) mn = min(mn, t[r--]);
            l >>= 1; r >>= 1;
        }
        return mn;
    }
};

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;
    vector<int> arr(n);
    for(int &x: arr) cin >> x;

    // prefix sum
    vector<ll> s(n+1);
    for (int i = 1; i <= n; i ++) s[i] = s[i-1] + arr[i-1];

    SegTree st;
    st.init(n);
    st.build(s);

    ll max_sum = LLONG_MIN;
    for (int r = 1; r <= n; r ++) {
        int L = max(0, r-b);
        int R = r - a;
        if (R < 0) continue;

        ll min_s = st.query(L,R);
        max_sum = max(max_sum, s[r] - min_s);
    }

    cout << max_sum << "\n";
}