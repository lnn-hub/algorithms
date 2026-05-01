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
bool visited[maxn] = {false};

void bfs(int start) {
    stack<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.top();
        q.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                q.push(v);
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
        int v, u; cin >> v >> u;
        adj[v].push_back(u);
        adj[u].push_back(v);
    }

    vector<int> ans;
    for (int i = 1; i <= n; i ++) {
        if (!visited[i]) {
            ans.push_back(i);
            bfs(i);
        }
    }

    cout << ans.size() - 1 << en;
    for (int i = 0; i < ans.size() - 1; i ++) {
        cout << ans[i] << " " << ans[i+1] << en;
    }
    return 0;
}