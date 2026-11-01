#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 0x3f3f3f3f;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    vector<int> dis(n + 1, INF), from(n + 1, -1), rcd(n + 1, -1);
    queue<int> q;

    dis[n] = 0;
    q.push(n);

    int now = n;
    int ans = -1;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        int l = u - a[u];
        if (l < 1) l = 1;

        int start = min(now - 1, u - 1);
        bool found = false;

        for (int v = start; v >= l; --v) {
            int nxt = v + b[v];
            if (nxt <= 0) {
                ans = dis[u] + 1;
                from[0] = u;
                rcd[0] = v;
                found = true;
                break;
            }
            if (dis[nxt] == INF) {
                dis[nxt] = dis[u] + 1;
                from[nxt] = u;
                rcd[nxt] = v;
                q.push(nxt);
            }
        }

        if (found) break;
        now = min(now, l);
        if (now <= 0) break;
    }

    if (ans == -1) {
        cout << -1 << endl;
        return;
    }

    cout << ans << endl;

    vector<int> path;
    path.push_back(0);
    while (path.back() != n) {
        path.push_back(from[path.back()]);
    }

    for (int i = (int)path.size() - 2; i >= 1; --i) {
        cout << rcd[path[i]] << ' ';
    }
    cout << rcd[0] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
