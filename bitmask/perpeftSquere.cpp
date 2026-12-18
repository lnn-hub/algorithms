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

bool win(string n, string sq) {
    int i = 0, j = 0;
    while (i < n.size() && j < sq.size()) {
        if (n[i] == sq[j]) j++;
        i++;
    }
    return sq.size() == j;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    int max_len = -1;

    for (long long i = 1; i * i <= 2e9; i ++) {
        string sq = to_string(i * i);

        if (win(s, sq)) {
            max_len = max(max_len, (int)sq.size());
        }
    }
    if (max_len == -1) cout << -1;
    else cout << s.size() - max_len;
    return 0;
}