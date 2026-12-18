#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

vector<int> z_algo(const string& s) {
    int n = sz(s);
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 0; i < n; i ++) {
        if (i <= r) z[i] = min(r-i+1, z[i-l]);
        while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
        if (i+z[i]-1 > r) { l = i; r = i+z[i]-1; }
    }
    return z;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    int n = sz(s);

    vector<int> z = z_algo(s);
    int len = sz(z);
    unordered_map<int,int> mp;
    int ans = 0;
    int max_len = 0;

    for (int i = 1; i < n; i++) {
        if (z[i] == n - i && max_len >= z[i]) {
            ans = z[i];
            break;
        }
        max_len = max(max_len, z[i]);
    }

    if (ans == 0) cout << "Just a legend\n";
    else cout << s.substr(0, ans) << en;;
    return 0;
}