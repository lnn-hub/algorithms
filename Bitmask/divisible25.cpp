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

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

void solve() {
    string s; cin >> s;
    int n = s.size();
    int maxLen = 0;

    for (int mask = 1; mask < (1 << n); mask ++) {
        string temp = "";

        for (int i = 0; i < n; i ++) {
            if (mask & (1 << i)) {
                temp += s[i];
            }
        }

        if (temp[0] == '0') continue;

        if ((temp.size() >= 2 && temp.substr(temp.size() - 2) == "00") ||
            (temp.size() >= 2 && temp.substr(temp.size() - 2) == "25") ||
            (temp.size() >= 2 && temp.substr(temp.size() - 2) == "50") ||
            (temp.size() >= 2 && temp.substr(temp.size() - 2) == "75")) {
            maxLen = max(maxLen, (int)temp.size());
        } 
    }
    cout << n - maxLen << '\n';
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}