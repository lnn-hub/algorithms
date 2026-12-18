#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

void solve() {
    int n; cin >> n;
    vector<string> grid(2);
    cin >> grid[0] >> grid[1];

    int ans = 0;

    for (int j = 0; j < n; ) {
        if (grid[0][j] == grid[1][j]) {
            j++;
        } else {
            if (j + 1 < n && grid[0][j+1] != grid[1][j+1]) {
                j += 2;
            } else {
                ans++;
                j++;
            }
        }
    }
    cout << ans << en;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}