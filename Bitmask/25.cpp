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

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

void solve() {
    string s; cin >> s;
    ll n = s.size();
    ll maxLen = 0;

    for (ll mask = 1; mask < (1 << n); mask++) {
        string temp = "";

        for (ll i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                temp += s[i];
            }
        }

        if (temp.empty() || temp[0] == '0') continue;

        int save = 0;
        if (temp.size() > 18) {
            save = temp.size() - 18;
            temp = temp.substr(save);
        }

        ll x = stoll(temp);
        if (x % 25 == 0) {
            maxLen = max(maxLen, (ll)temp.size() + save);
        }
    }

    cout << n - maxLen << '\n';
}

signed main() {
    boost;

    int t; cin >> t;
    while (t--) solve();

    return 0;
}