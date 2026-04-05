#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int MAXN = 100005;
vector<int> adj[MAXN];
bool visited[MAXN];

void dfs(int u) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;

    for (int i = 0; i < m; i ++) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    // holboost durdliin too
    int count = 0;

    // 1 -ees n hurtelh buh oroig shalgana
    for (int i = 1; i <= n; i ++) {
        if (!visited[i]) {
            // Шинэ, очоогүй орой таарвал DFS ажиллуулж, түүнтэй холбоотой бүх оройг тэмдэглэнэ
            dfs(i);
            count ++; // Шинэ бүрдэл олдсон тул тоог нэмнэ
        }
    }
    cout << count << '\n';
    return 0;
}