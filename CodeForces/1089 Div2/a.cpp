#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    iota(all(a), 1);
    reverse(all(a));

    for (int i : a) cout << i << " ";
    cout << en;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}