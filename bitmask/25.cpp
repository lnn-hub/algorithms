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

bool win(string s, string sum) {
    int i = 0, j = 0;
    while (s.size() > i && sum.size() > j) {
        if (s[i] == sum[j]) j++;
        i++;
    }
    return sum.size() == j;
}
void solve() {
    string s; cin >> s;
    int max_len = 0;
    long long sum = 0;

    for (int i = 1; i <= 2e8; i ++) {
        string sum = to_string(25 * i);

        if (win(s, sum)) {
            max_len = max(max_len, (int)sum.size());
        }
    }
    cout << s.size() - max_len << '\n';
}

signed main() {
    boost;

    int t; cin >> t;
    while (t--) solve();

    return 0;
}