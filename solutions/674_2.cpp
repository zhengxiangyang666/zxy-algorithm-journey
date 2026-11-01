#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    i64 x, y, h, l, dist;
};
const int dx[4] = { 0, 0, 1, -1 };
const int dy[4] = { 1, -1, 0, 0 };
void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<char>> mp(n + 1, vector<char>(m + 1));
    pair<int, int> st, ed;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> mp[i][j];
            if (mp[i][j] == 'S') st = { i, j };
            if (mp[i][j] == 'T') ed = { i, j };
        }
    }
    int total = (n + 1) * (m + 1) * 49;
    vector<char> vis(total, 0);

    queue<Node> q;
    q.push({ st.first, st.second, 0, 0, 0 });
    int startIdx = ((st.first - 1) * m + (st.second - 1)) * 49 + (0 + 3) * 7 + (0 + 3);
    vis[startIdx] = 1;

    i64 ans = -1;

    while (!q.empty()) {
        Node cur = q.front();
        q.pop();

        i64 x = cur.x, y = cur.y;
        i64 htimes = cur.h, ltimes = cur.l;
        i64 dist = cur.dist;

        if (x == ed.first && y == ed.second) {
            ans = dist;
            break;
        }

        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 1 || nx > n || ny < 1 || ny > m || mp[nx][ny] == '#')
                continue;

            i64 curh = 0, curl = 0;

            if (dy[d] != 0) {
                if (ltimes != 0 || htimes * dy[d] < 0 || htimes == 0) {
                    curh = dy[d];
                }
                else {
                    curh = htimes + dy[d];
                }
                curl = 0;
            }
            else {
                if (htimes != 0 || ltimes * dx[d] < 0 || ltimes == 0) {
                    curl = dx[d];
                }
                else {
                    curl = ltimes + dx[d];
                }
                curh = 0;
            }

            if (abs(curh) > 3 || abs(curl) > 3) continue;

            int idx = ((nx - 1) * m + (ny - 1)) * 49 + (curh + 3) * 7 + (curl + 3);
            if (!vis[idx]) {
                vis[idx] = 1;
                q.push({ nx, ny, curh, curl, dist + 1 });
            }
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
