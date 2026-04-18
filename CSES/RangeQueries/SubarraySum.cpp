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

const ll INF = (ll)4e18;

struct Node {
    ll sum, pref, suff, best;
};

struct Tree {
    int n; 
    vector<Node> t;

    Node merge(Node a, Node b) {
        Node res;

        res.sum = a.sum + b.sum;
        res.pref = max(a.pref, a.sum + b.pref);
        res.suff = max(b.suff, b.sum + a.suff);
        res.best = max({a.best, b.best, a.suff + b.pref});

        return res;
    }

    Node make_node(ll x) {
        return {x, max(0LL,x), max(0LL,x), max(0LL,x)};
    }

    void init(int n_) {
        n = n_;
        t.resize(4*n);
    }

    void build(int v,int l,int r,vector<ll>& a) {
        if(l==r){
            t[v] = make_node(a[l]);
            return;
        }

        int m=(l+r)/2;

        build(v<<1,l,m,a);
        build(v<<1|1,m+1,r,a);

        t[v] = merge(t[v<<1],t[v<<1|1]);
    }

    void update(int v,int l,int r,int pos,ll val){
        if(l==r){
            t[v] = make_node(val);
            return;
        }

        int m=(l+r)/2;

        if(pos<=m) update(v<<1,l,m,pos,val);
        else update(v<<1|1,m+1,r,pos,val);

        t[v] = merge(t[v<<1],t[v<<1|1]);
    }
};

signed main() {
    boost; 

    int n,m;
    cin >> n >> m;

    vector<ll> a(n+1);
    for(int i=1;i<=n;i++) cin >> a[i];

    Tree st;
    st.init(n);
    st.build(1,1,n,a);

    while(m--){
        int k;
        ll x;

        cin >> k >> x;

        st.update(1,1,n,k,x);

        cout << st.t[1].best << '\n';
    }

    return 0;
}