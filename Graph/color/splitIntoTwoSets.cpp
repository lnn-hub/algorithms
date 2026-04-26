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

bool isBi(int n, vector<vector<int>> &adj, vector<int> color) {
    for (int i = 1; i <= n; i ++) {
        if (color[i] == -1) {
            queue<int> q;
            q.push(i);
            color[i] = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        q.push(v);
                        color[v] = 1 - color[u];
                    } else if (color[v] == color[u]) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
void solve() {
    int n; cin >> n;
    vector<vector<int>> adj(n + 1);
    map<int, int> count;
    bool possible = true;

    for (int i = 0; i < n; i++) {
        int u, v; cin >> u >> v;
        count[u]++;
        count[v]++;
        if (u == v) possible = false; 
        adj[u].pb(v);
        adj[v].pb(u);
    }

    for (int i = 1; i <= n; i++) {
        if (count[i] != 2) {
            possible = false;
        }
    }

    if (!possible) {
        cout << "NO" << en;
        return;
    }

    vector<int> color(n + 1, -1);
    if (isBi(n, adj, color)) cout << "YES" << en;
    else cout << "NO" << en;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t; 
    while (t--) solve();

    return 0;
}