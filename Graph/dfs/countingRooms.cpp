#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int maxn = 1e3;
vector<int> adj[maxn];
vector<bool> visited[maxn];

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

    int row[4] = {1,-1,0,0};
    int col[4] = {0,0,1,-1};
    int cnt = 0;

    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j ++) {
            if (grid[i][j] == '.') {
                cnt++;
    
                stack<pair<int,int>> st;
                st.push({i, j});
                grid[i][j] = '#';

                while (!st.empty()) {
                    auto [x,y] = st.top();
                    st.pop();

                    for (int k = 0; k < 4; k ++) {
                        int xrow = row[k] + x;
                        int ycol = col[k] + y;

                        if (xrow >= 0 && xrow < n && ycol >= 0 && ycol < m && grid[xrow][ycol] == '.') {
                            grid[xrow][ycol] = '#';
                            st.push({xrow, ycol});
                        }
                    }
                }

            }            
        }
    }
    cout << cnt << en;
    return 0;
}