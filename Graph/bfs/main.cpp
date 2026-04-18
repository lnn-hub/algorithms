#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
bool visited[MAXN];
int dist[MAXN];

void bfs(int start_node) {
    queue<int> q;

    visited[start_node] = true;
    dist[start_node] = 0;
    q.push(start_node);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                dist[v] = dist[u] + 1; // Өмнөх оройн зай дээр 1-ийг нэмнэ
                q.push(v);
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

    for (int i = 0; i < m; i ++) {
        int u, v; 
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    // buh oroin zaig -1 (oroigu gsn ug)
    for (int i = 1; i <= n; i ++) {
        dist[i] = -1;
    }

    // 1-ees ehelj hailt hiih
    bfs(1);

    // n -r oroi deerh zaih hevleh
    cout << dist[n] << '\n';
    return 0;
}