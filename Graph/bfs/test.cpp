#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int maxn = 2e5 + 5;
vector<int> adj[maxn];
bool visited[maxn];
vector<int> p(maxn);

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; 
    cin >> n >> m;

    while (m--) {
        int u, v; 
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    queue<int> q;
    q.push(1);
    visited[1] = true;
    p[1] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                q.push(v);
                visited[v] = true;
                p[v] = u;
            }
        }
    }

    if (!visited[n]) {
        cout << "IMPOSSIBLE\n";
        exit(0);
    }

    int cur = n;
    vector<int> path;
    while (cur != -1) {
        path.pb(cur);
        cur = p[cur];
    }

    cout << sz(path) << en;
    for (int i = sz(path)-1; i >= 0; i --) {
        cout << path[i] << ' ';
    }
    cout << en;
    return 0;
}