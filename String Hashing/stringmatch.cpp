#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int maxn = 1e6 + 7; 
const ll M1 = 1e9 + 7;
const ll M2 = 1e9 + 9;
const ll P1 = 131;
const ll P2 = 137;

ll h1[maxn], p1[maxn];
ll h2[maxn], p2[maxn];

void build(const string& s) {
    int n = s.size();
    p1[0] = p2[0] = 1;
    h1[0] = h2[0] = 0;
    for (int i = 0; i < n; i++) {
        p1[i+1] = (p1[i] * P1) % M1;
        p2[i+1] = (p2[i] * P2) % M2;
        h1[i+1] = (h1[i] * P1 + (ll)s[i]) % M1;
        h2[i+1] = (h2[i] * P2 + (ll)s[i]) % M2;
    }
}

pair<ll, ll> get_hash(int i, int j) {
    ll res1 = (h1[j+1] - h1[i] * p1[j-i+1] % M1 + M1) % M1;
    ll res2 = (h2[j+1] - h2[i] * p2[j-i+1] % M2 + M2) % M2;
    return {res1, res2};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text, pattern;
    if (!(cin >> text >> pattern)) return 0;

    int n = text.size();
    int m = pattern.size();

    if (m > n) {
        cout << 0 << endl;
        return 0;
    }

    build(text);

    ll target1 = 0, target2 = 0;
    for (char c : pattern) {
        target1 = (target1 * P1 + (ll)c) % M1;
        target2 = (target2 * P2 + (ll)c) % M2;
    }

    int cnt = 0;
    for (int i = 0; i <= n - m; i++) {
        if (get_hash(i, i + m - 1) == make_pair(target1, target2)) {
            cnt++;
        }
    }

    cout << cnt << endl;
    return 0;
}