#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int maxn = 3e5 + 7;
const int m1 = 1e9 + 7;
const int m2 = 1e9 + 9;
const int P1 = 31, P2 = 37;

int h1[maxn], h2[maxn], p1[maxn], p2[maxn];

void build(string s) {
    int n = sz(s);
    h1[0] = h2[0] = 0;
    p1[0] = p2[0] = 1;

    for (int i = 0; i < n; i ++) {
        p1[i+1] = (p1[i] * P1) % m1;
        p2[i+1] = (p2[i] * P2) % m2;

        h1[i+1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % m1;
        h2[i+1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % m2;
    }
}
pair<ll,ll> get_hash(int i, int j) {
    ll res1 = (h1[j+1] - h1[i] * p1[j-i+1] % m1 + m1) % m1;
    ll res2 = (h2[j+1] - h2[i] * p2[j-i+1] % m2 + m2) % m2;
    return {res1, res2};
} 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string t;
    cin >> t;
    int n; cin >> n;

    while (n--) {

    return 0;
}