#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

int n, m;
int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char> (m));
    vector<vector<bool>> visited(n, vector<bool> (m, false));
    vector<vector<pair<int,int>>> p(n, vector<pair<int,int>>(m, {-1, -1}));

    int startX = -1, startY = -1;
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') {
                startX = i;
                startY = j;
            }
        }
    }

    queue<pair<int,int>> q;
    q.push({startX, startY});
    visited[startX][startY] = true;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int k = 0; k < 4; k ++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (visited[nx][ny]) continue;
            if (grid[nx][ny] == '#' || grid[nx][ny] == 'M') continue;

            visited[nx][ny] = true;
            p[nx][ny] = {x, y};
        }
    }

    return 0;
}