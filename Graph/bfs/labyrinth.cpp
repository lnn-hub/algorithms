#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define fi first
#define se second

int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};
char dc[4] = {'D','U','R','L'};

void bfs(int si, int sj, int n, int m, vector<vector<char>> &grid) {
    queue<pair<int,int>> q;
    q.push({si, sj});

    vector<vector<pair<int,int>>> parent(n, vector<pair<int,int>>(m, {-1,-1}));
    vector<vector<char>> dir(n, vector<char>(m));
    vector<vector<bool>> vis(n, vector<bool>(m,false));

    vis[si][sj] = true;

    int endx = -1, endy = -1;

    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx>=0 && nx<n && ny>=0 && ny<m &&
                !vis[nx][ny] && grid[nx][ny] != '#') {

                vis[nx][ny] = true;
                parent[nx][ny] = {x, y};
                dir[nx][ny] = dc[k];

                if (grid[nx][ny] == 'B') {
                    endx = nx;
                    endy = ny;
                    break;
                }

                q.push({nx, ny});
            }
        }
        if (endx != -1) break;
    }

    if (endx == -1) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";

    string path;
    pair<int,int> cur = {endx, endy};

    while (cur != make_pair(si, sj)) {
        path.push_back(dir[cur.fi][cur.se]);
        cur = parent[cur.fi][cur.se];
    }

    reverse(path.begin(), path.end());

    cout << path.size() << "\n";
    cout << path << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<char>> grid(n, vector<char>(m));

    int si = -1, sj = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') {
                si = i;
                sj = j;
            }
        }
    }

    bfs(si, sj, n, m, grid);

    return 0;
}