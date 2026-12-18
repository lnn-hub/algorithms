#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int maxn = 1e5 + 5;
vector<int> adj[maxn];
int parent[maxn];
bool visited[maxn] = {false};

void bfs(int start, int end) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                q.push(v);
                parent[v] = u;
                visited[v] = true;
            }
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    while (m--) {
        int u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    bfs(1, n);
    visited[1] = true;
    parent[1] = -1;

    if (!visited[n]) {
        cout << "IMPOSSIBLE" << en;
        return 0;
    }

    int cur = n;
    vector<int> path;
    while (cur != -1) {
        path.pb(cur);
        cur = parent[cur];
    }

    reverse(all(path));
    cout << sz(path) << '\n';
    for (int &i : path) cout << i << ' ';
    cout << en;
    return 0;
}