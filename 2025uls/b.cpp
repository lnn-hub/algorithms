#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;

vector<int> z_algo(const string& s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int n; cin >> n;
    string s; cin >> s;
    string rev = "";

    if (n & 1) rev = s.substr((n>>1) + 1);
    else rev = s.substr(n>>1);

    reverse(all(rev));

    string temp = s + '#' + rev;
    vector<int> z = z_algo(temp);
    // cout << temp << '\n';

    cout << z[n+1] << '\n';
    return 0;
}