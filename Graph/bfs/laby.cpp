#include <bits/stdc++.h>
using namespace std;

int n, m;

int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};
char dir[4] = {'D', 'U', 'R', 'L'};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    vector<vector<char>> grid(n, vector<char>(m));
    vector<vector<bool>> visited(n, vector<bool>(m, false));

    vector<vector<pair<int,int>>> parent(n, vector<pair<int,int>>(m, {-1, -1}));
    vector<vector<char>> moveDir(n, vector<char>(m));

    int sx = -1, sy = -1, ex = -1, ey = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') {
                sx = i; sy = j;
            }
            if (grid[i][j] == 'B') {
                ex = i; ey = j;
            }
        }
    }

    queue<pair<int,int>> q;
    q.push({sx, sy});
    visited[sx][sy] = true;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (visited[nx][ny]) continue;
            if (grid[nx][ny] == '#') continue;

            visited[nx][ny] = true;
            parent[nx][ny] = {x, y};
            moveDir[nx][ny] = dir[k];

            q.push({nx, ny});

            if (grid[nx][ny] == 'B') {
                string path;
                int cx = nx, cy = ny;

                while (!(cx == sx && cy == sy)) {
                    path.push_back(moveDir[cx][cy]);
                    auto p = parent[cx][cy];
                    cx = p.first;
                    cy = p.second;
                }

                reverse(path.begin(), path.end());

                cout << "YES\n";
                cout << path.size() << "\n";
                cout << path << "\n";
                return 0;
            }
        }
    }

    cout << "NO\n";
    return 0;
}