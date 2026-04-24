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

    void build(string s) {
        int n = s.size();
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

    string s, t; 
    cin >> s >> t;
    bool swaped = false;
    if (s.size() > t.size()) {
        swaped = true;
        swap(s, t);
    }

    int l = 1, r = s.size();

    Hash hash1, hash2;
    hash1.build(s);
    hash2.build(t);
    int a = 0, b = 0, c = 0, d = 0;
    vector<pair<ull, int>> hashes;
    hashes.reserve(s.size());

    while (l <= r) {
        int mid = l + (r - l) / 2;
        hashes.clear();

        for (int i = 0; i+mid-1 < s.size(); i ++) {
            ull temp = hash1.get(i, i+mid-1);
            hashes.pb({temp, i});
        }

        sort(all(hashes));

        bool con = false;
        int idx_s = 0, idx_t = 0;

        for (int i = 0; i+mid-1 < t.size(); i ++) {
            ull temp = hash2.get(i, i+mid-1);

            auto it = lower_bound(all(hashes), make_pair(temp, -1));
            if (it != hashes.end() && it->first == temp) {
                idx_s = it->second;
                idx_t = i;
                con = true;
                break;
            }
        }

        if (con) {
            a = idx_s;
            b = idx_s+mid;
            c = idx_t; 
            d = idx_t+mid;

            l = mid+1;
        } else {
            r = mid-1;
        }
    }

    if (swaped) cout << c << " " << d << " " << a << " " << b << en;
    else cout << a << " " << b << " " << c << " " << d << en;
    return 0;
}