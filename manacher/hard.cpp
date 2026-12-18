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
    int n = sz(s);
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 0; i < n; i ++) {
        if (i <= r) z[i] = min(r-i+1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
        if (i+z[i]-1 > r) {
            l = i;
            r = i + z[i] -1;
        }
    }
    return z;
}
string prepare(string s) {
    string res = "#";
    for (char c : s) {
        res += c;
        res += '#';
    }
    return res;
}
string temu(string s) {
    string t = prepare(s);
    int n = sz(t);
    vector<int> p(n, 0);
    int c = 0;
    int r = 0;

    for (int i = 0; i < n; i ++) {
        int mirror = 2 * c - i;
        if (i < r) p[i] = min(p[mirror], r - i);
        while (i+1+p[i]<n && i-1-p[i]>=0 && t[i+1+p[i]]==t[i-1-p[i]]) {
            p[i]++;
        }
        if (i+p[i] > r) {
            c = i;
            r = i+p[i];
        }
    }
    int max_len = 0;
    int center = 0;
    for (int i = 0; i < n; i ++) {
        if (p[i] > max_len) {
            max_len = p[i];
            center = i;
        }
    }
    return s.substr((center-max_len) / 2, max_len);
}
void solve() {
    string s; cin >> s;
    int n = s.size();

    string rev = s;
    reverse(all(rev));

    string temp = s + '#' + rev;
    vector<int> z = z_algo(temp);

    int len = 0;
    for (int i = n+1; i < sz(temp); i ++) {
        if (i + z[i] == sz(temp)) {
            len = z[i];
        }
    }
    
    string pre = s.substr(0, len);
    string suf = s.substr(n - len);
    string middle = s.substr(len, n - 2 * len);

    string pal = temu(middle);
    cout << pre + pal + suf << en;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}