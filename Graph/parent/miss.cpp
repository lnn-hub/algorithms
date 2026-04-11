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

void bfs(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;
    parent[1] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int &v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
                parent[v] = u;
            } 
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;

    while (m--) {
        int u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    bfs(1);
    if (!parent[n]) {
        cout << "IMPOSSIBLE" << en;
        exit(0);
    } 

    vector<int> path;
    int cur = n;
    while (cur != -1) {
        path.pb(cur);
        cur = parent[cur];
    }
    cout << sz(path) << en;
    for (int i = sz(path)-1; i >= 0; i --) cout << path[i] << " ";
    cout << en;
    return 0;
}