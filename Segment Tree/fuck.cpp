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

vector<int> test(const string& s) {
    int n = sz(s);
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
        if (i + z[i] - 1 > r) {l = i; r = i + z[i] - 1;}
    }
    return z;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    string s; cin >> s;
    string temp = s + '#' + s;
    vector<int> z = test(temp);
    map<int,int> mp;

    // for (int i = 0; i < sz(z); i ++) {
    //     cout << z[i] << " ";
    // }

    for (int i = 1; i < sz(z); i ++) {
        mp[z[i]]++;
    }

    int cnt = 0;
    for (auto& p : mp) {
        if (p.fi == 0) continue;
        cnt++;
    }
    
    cout << cnt << '\n';
    for (auto& p : mp) {
        if (p.fi == 0) continue;
        cout << p.fi << " " << p.se << '\n';
    }

    return 0;
}