#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Node {
    int h, r, c, id;
};
bool cmp(const Node& x, const Node& y) {
    return x.h > y.h;
}
void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> h(n, vector<int>(m));
    vector<Node> a;
    a.reserve(n * m);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> h[i][j];
            a.push_back({ h[i][j], i, j, i * m + j });
        }
    }
    sort(a.begin(), a.end(), cmp);
    vector<bool> win(n * m, false);
    int dirs[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    for (const Node& cell : a) {
        int r = cell.r, c = cell.c, id = cell.id;
        bool canWin = false;

        for (int d = 0; d < 4; ++d) {
            int nr = r + dirs[d][0];
            int nc = c + dirs[d][1];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

            if (h[nr][nc] > h[r][c]) {
                int nid = nr * m + nc;
                if (!win[nid]) {
                    canWin = true;
                    break;
                }
            }
        }

        win[id] = canWin;
    }
    int q;
    cin >> q;
    while (q--) {
        int r, c;
        cin >> r >> c;
        --r;
        --c;
        int id = r * m + c;
        cout << (win[id] ? "First" : "Second") << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
