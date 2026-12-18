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

bool isSquare(ll x) {
    long long a = sqrtl(x);
    return a * a == x;
}

signed main() {
    boost;

    string str; cin >> str;
    int n = str.size();
    int maxLen = -1;

    for (int mask = 1; mask < (1 << n); mask++) {
        // cout << mask << " : " << mask << '\n';
        string temp = "";

        for (int i = 0; i < n; i ++) {
            if (mask & (1 << i)) {
                temp += str[i];
            }
        }

        cout << temp << '\n';
        if (temp[0] == '0') continue;

        ll x = stoll(temp);
        if (isSquare(x)) {
            maxLen = max(maxLen, (int)temp.size());
        }
    }

    if (maxLen == -1) cout << -1 << '\n';
    else cout << n - maxLen << '\n';

    return 0;
}