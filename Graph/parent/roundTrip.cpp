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
bool visited[maxn];

int start_node = -1, end_node = -1;

bool dfs(int start) {
    stack<pair<int,int>> st;
    st.push({start, -1});

    while (!st.empty()) {
        auto [u, p] = st.top();
        st.pop();

        if (visited[u]) continue;
        visited[u] = true;
        parent[u] = p;

        for (int v : adj[u]) {
            if (v == p) continue;

            if (visited[v]) {
                start_node = v;
                end_node = u;
                return true;
            }

            st.push({v, u});
        }
    }
    return false;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            if (dfs(i)) break;
        }
    }

    if (start_node == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<int> cycle;
    cycle.push_back(start_node);

    for (int v = end_node; v != start_node; v = parent[v]) {
        cycle.push_back(v);
    }
    cycle.push_back(start_node);

    reverse(cycle.begin(), cycle.end());

    cout << cycle.size() << "\n";
    for (int x : cycle) cout << x << " ";
}