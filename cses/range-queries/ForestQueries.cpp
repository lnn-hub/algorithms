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
 
const int MID = 1e5 + 7;
 
signed main() {
    boost;
 
    int n, q; 
    cin >> n >> q;

    vector<string> grid(n);
    for (int i = 0; i < n; i ++) cin >> grid[i];

    vector<vector<int>> pref(n+1, vector<int>(n+1, 0));
 
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            int val = (grid[i-1][j-1] == '*');

            pref[i][j] =
                pref[i-1][j] +
                pref[i][j-1] -
                pref[i-1][j-1] +
                val;
        }
    }

    while (q--) {
        int y1, x1, y2, x2;
        cin >> y1 >> x1 >> y2 >> x2;

        int ans =
            pref[y2][x2]
            - pref[y1-1][x2]
            - pref[y2][x1-1]
            + pref[y1-1][x1-1];

        cout << ans << '\n';
    }
 
    return 0;
}