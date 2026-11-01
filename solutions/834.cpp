#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

int n, m, N, M;
vector<string> g;
vector<vector<int>> dist;

struct Node {
    int x, y, steps;
};

bool check(int T) {
    vector<vector<bool>> vis(N, vector<bool>(M, false));
    queue<Node> q;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (g[i][j] == 'X' && dist[i][j] > T) {
                vis[i][j] = true;
                q.push({i, j, T});
            }
        }
    }

    while (!q.empty()) {
        Node cur = q.front();
        q.pop();
        if (cur.steps == 0) continue;
        for (int k = 0; k < 8; ++k) {
            int nx = cur.x + dx[k], ny = cur.y + dy[k];
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            if (g[nx][ny] != 'X' || vis[nx][ny]) continue;
            vis[nx][ny] = true;
            q.push({nx, ny, cur.steps - 1});
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (g[i][j] == 'X' && !vis[i][j]) return false;
        }
    }
    return true;
}

void solve() {
    cin >> n >> m;
    N = n + 2;
    M = m + 2;
    g.assign(N, string(M, '.'));
    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j) {
            g[i][j] = s[j - 1];
        }
    }

    dist.assign(N, vector<int>(M, -1));
    queue<pair<int, int>> q;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (g[i][j] == '.') {
                dist[i][j] = 0;
                q.push({i, j});
            }
        }
    }
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int k = 0; k < 8; ++k) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            if (dist[nx][ny] == -1 && g[nx][ny] == 'X') {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }

    int low = 0, high = max(n, m) + 1, ans = 0;
    while (low <= high) {
        int mid = (low + high) >> 1;
        if (check(mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    vector<string> best(n, string(m, '.'));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (g[i][j] == 'X' && dist[i][j] > ans) {
                best[i - 1][j - 1] = 'X';
            }
        }
    }

    cout << ans << endl;
    for (int i = 0; i < n; ++i) {
        cout << best[i] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
