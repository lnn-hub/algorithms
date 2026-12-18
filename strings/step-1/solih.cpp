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

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    string res = "";
    string check = "AOEUIYaoeuiy";

    for (char c : s) {
        if (check.find(c) == string::npos) {
            res += '.';
            res += (c | ' ');
        }
    }
    cout << res << en;
    return 0;
}
