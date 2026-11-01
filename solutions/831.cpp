#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200010;

int n;
int p[MAXN], col[MAXN];
int vis[MAXN], ok[MAXN];
int cyc[MAXN];

bool check(int step, int len) {
    for (int i = 0; i < step; ++i) {
        bool flag = true;
        int cur = i;
        for (int j = 0; j < len / step; ++j) {
            if (col[cyc[cur]] != col[cyc[(cur + step) % len]]) {
                flag = false;
                break;
            }
            cur = (cur + step) % len;
        }
        if (flag) return true;
    }
    return false;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 1; i <= n; ++i) cin >> col[i];

    // 清空 vis 和 ok
    for (int i = 1; i <= n; ++i) vis[i] = ok[i] = 0;

    for (int i = 1; i <= n; ++i) {
        if (vis[i]) continue;
        int cur = i, len = 0;
        while (!vis[cur]) {
            vis[cur] = 1;
            cyc[len++] = cur;
            cur = p[cur];
        }

        for (int j = 1; j * j <= len; ++j) {
            if (len % j == 0) {
                if (check(j, len)) ok[j] = 1;
                if (check(len / j, len)) ok[len / j] = 1;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (ok[i]) {
            cout << i << endl;
            return;
        }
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
