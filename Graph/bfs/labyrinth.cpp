#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char> (m));
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            cin >> grid[i][j];
        }
    }

    int xd[4] = {1,-1,0,0};
    int yd[4] = {0,0,1,-1};

    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            if (grid[i][j] == 'A') {
                queue<pair<int,int>> q;
                q.push({i,j});
                grid[i][j] = '#';

                while (!q.empty()) {
                    auto [x,y] = q.front();
                    q.pop();

                    
                }
            }
        }
    }

    return 0;
}