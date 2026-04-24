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
    string s; cin >> s;
    int n = sz(s);

    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n];
        char b = s[(j + k) % n];

        if (a == b) {
            k++;
            continue;
        }

        if (a > b) {
            i = i + k + 1;
            if (i == j) i++;
        } else {
            j = j + k + 1;
            if (i == j) j++;
        }
        k = 0;
    }
    cout << min(i, j)+1 << en;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();
    return 0;
}