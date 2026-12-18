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

const int maxn = 1e5 + 5;
vector<int> adj[maxn];
vector<int> parent(maxn);
bool visited[maxn] = {false};

void bfs(int st) {
    visited[st] = true;
    queue<int> q;
    q.push(st);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
                parent[v] = u;
            }
        }
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;

    while (m--) {
        int v, u; cin >> v >> u;
        adj[v].push_back(u);
        adj[u].push_back(v);
    }
    parent[1] = -1;
    bfs(1);

    if (!visited[n]) {
        cout << "IMPOSSIBLE" << en;
        exit(0);
    } 
    
    int curr = n;
    vector<int> path;
    path.reserve(n);

    while (curr != -1) {
        path.push_back(curr);
        curr = parent[curr];
    }

    cout << sz(path) << en;
    for (int i = sz(path)-1; i >= 0; i --) cout << path[i] << " ";
    return 0;
}
