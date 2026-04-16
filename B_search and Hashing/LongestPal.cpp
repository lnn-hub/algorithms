#include <bits/stdc++.h>
using namespace std;

#define sz(x) ((int)(x).size())
#define en '\n'

typedef long long ll;

const int maxn = 1e6 + 7;
const int m1 = 1e9 + 7;
const int m2 = 1e9 + 9;
const int P1 = 31, P2 = 37;

ll h1[maxn], h2[maxn], rh1[maxn], rh2[maxn], p1[maxn], p2[maxn];

void build(const string& s, int n) {
    p1[0] = 1; p2[0] = 1;
    for (int i = 0; i < n; i++) {
        p1[i+1] = (p1[i] * P1) % m1;
        p2[i+1] = (p2[i] * P2) % m2;

        h1[i+1] = (h1[i] * P1 + (s[i]-'a'+1)) % m1;
        h2[i+1] = (h2[i] * P2 + (s[i]-'a'+1)) % m2;
    }
    for (int i = 0; i < n; i++) {
        rh1[i+1] = (rh1[i] * P1 + (s[n-1-i]-'a'+1)) % m1;
        rh2[i+1] = (rh2[i] * P2 + (s[n-1-i]-'a'+1)) % m2;
    }
}
inline bool is_palin(int i, int j, int n) {
    ll f1 = (h1[j+1] - (h1[i] * p1[j-i+1]) % m1 + m1) % m1;
    ll f2 = (h2[j+1] - (h2[i] * p2[j-i+1]) % m2 + m2) % m2;

    int l = n - 1 - j;
    int r = n - 1 - i;
    ll b1 = (rh1[r+1] - (rh1[l] * p1[r-l+1]) % m1 + m1) % m1;
    ll b2 = (rh2[r+1] - (rh2[l] * p2[r-l+1]) % m2 + m2) % m2;

    return (f1 == b1 && f2 == b2);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int n = sz(s);
    build(s, n);

    int max_len = 0, start_idx = 0;

    for (int i = 0; i < n; i++) {
        int low = 0, high = min(i, n - 1 - i), best_r = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (is_palin(i - mid, i + mid, n)) {
                best_r = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        if (2 * best_r + 1 > max_len) {
            max_len = 2 * best_r + 1;
            start_idx = i - best_r;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        int low = 1, high = min(i + 1, n - 1 - i), best_r = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (is_palin(i - mid + 1, i + mid, n)) {
                best_r = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        if (2 * best_r > max_len) {
            max_len = 2 * best_r;
            start_idx = i - best_r + 1;
        }
    }

    for(int i = start_idx; i < start_idx + max_len; i++) {
        cout << s[i];
    }
    cout << en;

    return 0;
}