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

void dfs(int start) {
    stack<int> st;
    st.push(start);
    visited[start] = true;

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                st.push(v);
                visited[v] = true;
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

    vector<int> ans;
    for (int i = 1; i <= n; i ++) {
        if (!visited[i]) {
            ans.pb(i);
            dfs(i);
        }
    }
    cout << sz(ans) - 1 << en;
    for (int i = 0; i < sz(ans)-1; i ++) {
        cout << ans[i] << ' ' << ans[i+1] << en;
    }
    return 0;
}