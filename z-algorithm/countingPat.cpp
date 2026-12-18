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

const int m1 = 1e9 + 7, m2 = 1e9 + 9;
const int P1 = 31, P2 = 37;

struct Hash {
    vector<ll> h1, h2, p1, p2;

    void build(const string &s) {
        int n = sz(s);
        h1.assign(n+1, 0);
        h2.assign(n+1, 0);
        p1.assign(n+1, 1);
        p2.assign(n+1, 1);

        for (int i = 0; i < n; i ++) {
            p1[i+1] = p1[i] * P1 % m1;
            p2[i+1] = p2[i] * P2 % m2;

            h1[i+1] = (h1[i] * P1 + (s[i]-'a'+1)) % m1;
            h2[i+1] = (h2[i] * P2 + (s[i]-'a'+1)) % m2;
        }
    }
    ull get(int i, int j) {
        ll a = (h1[j+1] - (h1[i] * p1[j-i+1]) % m1 + m1) % m1;
        ll b = (h2[j+1] - (h2[i] * p2[j-i+1]) % m2 + m2) % m2;
        return ((ull)a << 32) | b;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    int n = sz(s);
    int k; cin >> k;

    Hash hash1, hash2;
    hash1.build(s);

    while (k--) {
        ll cnt = 0;

        string pat; cin >> pat;
        int m = sz(pat);

        ull target_h1 = 0, target_h2 = 0;
        for (char c : pat) {
            target_h1 = (target_h1 * P1 + (c - 'a' + 1)) % m1;
            target_h2 = (target_h2 * P2 + (c - 'a' + 1)) % m2;
        }
        ull target = ((ull)target_h1 << 32) | target_h2;

        for (int i = 0; i+m-1 < n; i ++) {
            if (target == hash1.get(i, i+m-1)) cnt++;
        }
        cout << cnt << en;
    }
    return 0;
}
