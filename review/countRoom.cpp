#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
#define sz(x) (int)(x).size()
#define en '\n'

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<char>> grid(n, vector<char>(m));
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            cin >> grid[i][j];
        }
    }

    int dx[4] = {1,-1,0,0};
    int dy[4] = {0,0,1,-1};
    int cnt = 0;
    queue<pair<int,int>> q;

    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            if (grid[i][j] == '.') {
                cnt++;
                q.push({i,j});
                grid[i][j] = '#';

                while (!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();

                    for (int k = 0; k < 4; k ++) {
                        int row = dx[k] + x;
                        int col = dy[k] + y;

                        if (row>=0 && row<n && col>=0 && col<m && grid[row][col] == '.') {
                            q.push({row, col});
                            grid[row][col] = '#';
                        }
                    }
                }
            }
        }
    }
    cout << cnt << en;
    return 0;
}