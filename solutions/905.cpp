#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2005;
const int INF = 1e9;

int n, m;
char mp[MAXN][MAXN];

int dx[8] = {0, 0, 1, -1, 1, -1, 1, -1};
int dy[8] = {1, -1, 0, 0, 1, -1, -1, 1};

bool check(int x, int y) {
    if (x < 1 || x > n || y < 1 || y > m) return false;
    for (int i = 0; i < 4; i++) {
        int xx = x + dx[i], yy = y + dy[i];
        if (xx >= 1 && xx <= n && yy >= 1 && yy <= m && mp[xx][yy] == '#')
            return false;
    }
    return true;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> mp[i][j];
        }
    }

    vector<vector<int>> dist(n + 1, vector<int>(m + 1, INF));
    vector<vector<pair<int, int>>> from(n + 1, vector<pair<int, int>>(m + 1, {0, 0}));
    deque<pair<int, int>> q;

    for (int i = 1; i <= n; i++) {
        if (mp[i][1] == '#') {
            dist[i][1] = 0;
            q.push_front({i, 1});
        } else if (check(i, 1)) {
            dist[i][1] = 1;
            q.push_back({i, 1});
        }
    }

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop_front();

        for (int i = 4; i < 8; i++) {
            int xx = x + dx[i], yy = y + dy[i];
            if (xx < 1 || yy < 1 || xx > n || yy > m) continue;
            if (!check(xx, yy)) continue;

            int val = (mp[xx][yy] == '#' ? 0 : 1);
            if (dist[xx][yy] > dist[x][y] + val) {
                dist[xx][yy] = dist[x][y] + val;
                from[xx][yy] = {x, y};
                if (val == 0) q.push_front({xx, yy});
                else q.push_back({xx, yy});
            }
        }
    }

    int ans = INF;
    int mx = -1;
    for (int i = 1; i <= n; i++) {
        if (dist[i][m] < ans) {
            ans = dist[i][m];
            mx = i;
        }
    }

    if (ans == INF) {
        cout << "NO" << endl;
    } else {
        cout << "YES" << endl;

        int x = mx, y = m;
        while (x >= 1 && y >= 1) {
            if (mp[x][y] == '.') mp[x][y] = '#';
            auto p = from[x][y];
            if (p.first == 0 && p.second == 0) break;
            x = p.first;
            y = p.second;
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                cout << mp[i][j];
            }
            cout << endl;
        }
    }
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
