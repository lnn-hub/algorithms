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

const int maxn = 250000 + 7;
const int m1 = 1e9 + 7, m2 = 1e9 + 9;
const int P1 = 31, P2 = 37;

struct Hash {
    vector<ll> h1, h2, p1, p2;
    int n;

    void build(string s) {
        n = sz(s);
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);

        for (int i = 0; i < n; i++) {
            p1[i + 1] = (p1[i] * P1) % m1;
            p2[i + 1] = (p2[i] * P2) % m2;

            h1[i + 1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % m1;
            h2[i + 1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % m2;
        }
    }
    ull get_hash(int i, int j) {
        if (i > j) return 0;
        ll res1 = (h1[j + 1] - (h1[i] * p1[j - i + 1]) % m1 + m1) % m1;
        ll res2 = (h2[j + 1] - (h2[i] * p2[j - i + 1]) % m2 + m2) % m2;
        return (res1 << 32) ^ res2;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    if (!(cin >> a >> b)) return 0;

    Hash hash1, hash2;
    hash1.build(a);
    hash2.build(b);

    int n = sz(a), m = sz(b);
    int l = 1, r = min(n, m);
    int ans = 0;

    vector<ull> hashes;
    hashes.reserve(n);

    while (l <= r) {
        int mid = l + (r - l) / 2;
        bool con = false;
        hashes.clear();

        for (int i = 0; i + mid <= n; i++) {
            hashes.pb(hash1.get_hash(i, i + mid - 1));
        }
        
        sort(all(hashes));

        for (int i = 0; i + mid <= m; i++) {
            ull target = hash2.get_hash(i, i + mid - 1);
            if (binary_search(all(hashes), target)) {
                con = true;
                break;
            }
        }

        if (con) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    cout << ans << en;

    return 0;
}