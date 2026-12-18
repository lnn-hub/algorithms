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

bool isBi(int n, vector<vector<int>> &adj) {
    vector<int> color(n+1, -1);
    vector<int> one, two;

    for (int i = 1; i <= n; i ++) {
        if (adj[i].empty()) continue;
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
        if (color[i] == 0) one.pb(i);
        else if (color[i] == 1) two.pb(i);
    }

    cout << sz(two) << en;
    for (int i : two) cout << i << " ";
    cout << en;
    
    cout << sz(one) << en;
    for (int i : one) cout << i << " ";
    cout << en;

    return true;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; 
    cin >> n >> m;
    vector<vector<int>> adj(n+1);
    while (m--) {
        int v, u; 
        cin >> v >> u;
        adj[v].push_back(u);
        adj[u].push_back(v);
    }

    if (!isBi(n, adj)) cout << -1 << en;
    return 0;
}