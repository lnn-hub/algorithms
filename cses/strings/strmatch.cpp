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

signed main() {
    boost;

    string s; cin >> s;
    string pattern; cin >> pattern;

    int cnt = 0;
    for (int i = 0;  i < s.size(); i ++) {
        if (s.substr(i, pattern.size()) == pattern) {
            cnt++;
        }
    }

    cout << cnt << '\n';
    return 0;
}