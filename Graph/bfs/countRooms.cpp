#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};

void bfs(int i, int j, int n, int m, vector<vector<char>> &grid) {
    queue<pair<int,int>> q;
    q.push({i, j});
    grid[i][j] = '#';

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int k = 0; k < 4; k ++) {
            int row = x + dx[k];
            int col = y + dy[k];

            if (row>=0 && row<n && col>=0 && col<m && grid[row][col]=='.') {
                grid[row][col] = '#';
                q.push({row, col});
            }
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<char>> grid(n, vector<char> (m));
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            cin >> grid[i][j];
        }
    }

    int ans = 0;
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            if (grid[i][j] == '.') {
                bfs(i, j, n, m, grid);
                ans++;
            }
        }
    }

    cout << ans; 
    return 0;
}