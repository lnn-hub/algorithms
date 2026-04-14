#include <bits/stdc++.h>
using namespace std;

const int N = 3005;

vector<int> adj[N];
vector<unordered_set<int>> forbidden[N];

int dista[N][N];
pair<int,int> parent[N][N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    for (int i = 1; i <= n; i++) {
        forbidden[i].resize(n + 1);
    }

    for (int i = 0; i < m; i++) {
        int u, v;                                             
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 0; i < k; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        forbidden[a][b].insert(c);
    }

    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
            dista[i][j] = -1;

    queue<pair<int,int>> q;

    dista[0][1] = 0;
    parent[0][1] = {-1, -1};
    q.push({0, 1});

    while (!q.empty()) {
        auto [u, v] = q.front();
        q.pop();

        for (int to : adj[v]) {
            if (u != 0 && forbidden[u][v].count(to))
                continue;

            if (dista[v][to] == -1) {
                dista[v][to] = dista[u][v] + 1;
                parent[v][to] = {u, v};
                q.push({v, to});
            }
        }
    }

    int best_prev = -1, best_last = n;

    for (int i = 0; i <= n; i++) {
        if (dista[i][n] != -1) {
            if (best_prev == -1 || dista[i][n] < dista[best_prev][n]) {
                best_prev = i;
            }
        }
    }

    if (best_prev == -1) {
        cout << -1 << "\n";
        return 0;
    }

    vector<int> path;
    int a = best_prev, b = n;

    while (a != -1) {
        path.push_back(b);
        auto p = parent[a][b];
        a = p.first;
        b = p.second;
    }

    reverse(path.begin(), path.end());

    cout << path.size() - 1 << "\n";
    for (int x : path) cout << x << " ";
    cout << "\n";

    return 0;
}