#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

vector<int> z_algo(const string &s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 0; i < n; i ++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
        if (i+z[i]-1 > r) { l = i; r = i+z[i]-1; } 
    }
    return z;
}
void solve() {
    int n, l, r; 
    cin >> n >> l >> r;
    string s; cin >> s;

    vector<int> z = z_algo(s);
    z[0] = s.size();

    vector<int> ans;
    int temp = z[0];
    int cnt = 1;

    for (int i = 1; i < z.size(); i ++) {
        if (z[i] != 0) {
            ans.pb(min(cnt, temp));

            temp = z[i];
            cnt = 1;
        } else if (temp == 0){
            cnt = 1;
            ans.pb(0);
            continue;
        } else {
            cnt++;
            ans.pb(z[i]);
        }
    }
    ans.pb(cnt);

    sort(all(ans), greater<int>());
    // for (int i = 0; i < n; i ++) {
    //     cout << ans[i] << " ";
    // } 
    cout << ans[l-1] << en;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();
    return 0;
}