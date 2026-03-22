#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> dist;

int bfs(int start) {
    int n = adj.size();
    dist.assign(n, -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    
    int farthest = start;
    
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
                if (dist[v] > dist[farthest]) farthest = v;
            }
        }
    }
    return farthest;
}

int main() {
    int n;
    cin >> n;
    adj.resize(n+1); 
    for (int i = 0; i < n-1; i++) {
        int a,b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    int u = bfs(1);      
    int v = bfs(u);      
    cout << dist[v] << "\n"; 
}