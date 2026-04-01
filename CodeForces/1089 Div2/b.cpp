#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define ff first
#define ss second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

void solve() {
    int n; cin >> n;
    vector<pair<int,int>> arr(n+1);
    
    for (int i = 1; i <= n; i ++) {
        int val; cin >> val;
        arr[i].ff = val;
        arr[i].ss = 0;
    }

    int ans = 0;
    for (int i = 1; i <= n; i ++) {
        if (arr[arr[i].ff].ss == 0) {
            ans ++;
            arr[arr[i].ff].ss = 1;
        } else {
            break;
        }
    }

    cout << ans << '\n';
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}