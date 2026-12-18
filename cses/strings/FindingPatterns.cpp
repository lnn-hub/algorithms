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

vector<int> z_algo(const string& s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }   
    }
    z[0] = n;
    return z;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    string s; cin >> s;
    ll k; cin >> k;

    while (k--) {
        string need; 
        cin >> need;

        string temp = need + '#' + s; 
        int n = need.size();
        vector<int> z = z_algo(temp);

        bool found = false;
        for (int i = n+1; i < (int)z.size(); i ++) {
            if (z[i] >= n) {
                yes;
                found = true;
                break;
            }
        }
        if (!found) no;
    }

    return 0;
}