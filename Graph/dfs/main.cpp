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

// Стек ашигласан DFS функц
void dfs(int start_node) {
    stack<int> s;
    s.push(start_node);
    visited[start_node] = true;

    while (!s.empty()) {
        int u = s.top();
        s.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                s.push(v);
            }
        }
    }
}

signed main() {
    // Оролт, гаралтыг хурдасгах
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; 
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u); // Хоёр тал руугаа ирмэгтэй
    }

    // Холбоост бүрдлийн тоо
    int count = 0;

    // 1-ээс n хүртэлх бүх оройг шалгана
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            dfs(i);
            count++; // Шинэ бүрдэл олдсон тул тоог нэмнэ
        }
    }
    
    cout << count << en;
    return 0;
}