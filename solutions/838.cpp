#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int a[MAXN], b[MAXN];
bool vis[MAXN];
vector<int> ring[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) ring[i].clear();
    for (int i = 1; i <= n; i++) vis[i] = false;

    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (b[i] != -1) {
            if (vis[b[i]]) {
                cout << "NO" << endl;
                return;
            }
            vis[b[i]] = true;
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front(); q.pop();
        int nxt = a[u];
        if (b[nxt] == -1) {
            int val = a[b[u]];
            if (vis[val]) {
                cout << "NO" << endl;
                return;
            }
            vis[val] = true;
            b[nxt] = val;
            q.push(nxt);
        } else {
            if (b[nxt] != a[b[u]]) {
                cout << "NO" << endl;
                return;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (!vis[a[i]]) {
            int cnt = 0;
            int t = a[i];
            int mnpos = i;
            while (!vis[a[t]]) {
                cnt++;
                vis[a[t]] = true;
                if (a[t] < a[mnpos]) mnpos = t;
                t = a[t];
            }
            ring[cnt].push_back(mnpos);
        }
    }

    for (int len = 1; len <= n; len++) {
        sort(ring[len].begin(), ring[len].end(), [&](int x, int y) {
            return a[x] > a[y];
        });
    }

    for (int i = 1; i <= n; i++) {
        if (b[i] == -1) {
            int cnt = 1;
            int t = a[i];
            while (t != i) {
                cnt++;
                t = a[t];
            }
            if (ring[cnt].empty()) {
                cout << "NO" << endl;
                return;
            }
            int x = ring[cnt].back();
            ring[cnt].pop_back();
            t = i;
            for (int j = 1; j <= cnt; j++) {
                b[t] = a[x];
                t = a[t];
                x = a[x];
            }
        }
    }

    cout << "YES" << endl;
    for (int i = 1; i <= n; i++) {
        cout << b[i] << (i == n ? '\n' : ' ');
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
