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

const ll mod = 1e9 + 7;

struct Command {
    char type;
    ll a, b;
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<Command> com(n+1);

    for (int i = 1; i <= n; i ++) {
        cin >> com[i].type;
        if (com[i].type == 'S') {
            cin >> com[i].a >> com[i].b;
        }
    }

    while (q--) {
        int l, r;  
        ll k, x, y;
        cin >> l >> r >> k >> x >> y;

        while (k--) {
            for (int i = l; i <= r; i ++) {
                if (com[i].type == 'S') {
                    x += com[i].a;
                    y += com[i].b;
                } else if (com[i].type == 'T') {
                    ll temp = x;
                    x = y;
                    y = (-temp -y) % mod;
                }
            }
        }

        cout << (x + mod) % mod << " " << (y + mod) % mod << en;
    }
    return 0;
}