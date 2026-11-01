#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
bool vis[MAXN][2];
int pos[MAXN];

void solve() {
    i64 s, k;
    cin >> s >> k;
    if (s % k == 0) { cout << k << '\n'; return; }
    if (s > k * k) { cout << max(1LL, k - 2) << '\n'; return; }

    int n = (int)s;
    for (int i = 0; i <= n; ++i) vis[i][0] = vis[i][1] = 0;

    vis[k][1] = 1;
    int x = (int)k, d = 1;

    while (true) {
        if (d) {
            for (int i = 0; i + x <= n; ++i)
                if (vis[i][d]) vis[i + x][d] = 1;
        } else {
            for (int i = n; i >= x; --i)
                if (vis[i][d]) vis[i - x][d] = 1;
        }
        if (vis[n][d]) { cout << x << '\n'; return; }

        int cnt = 0;
        for (int i = 0; i <= n; ++i)
            if (vis[i][d]) pos[cnt++] = i;

        int nx = max(x - 1, 1), nd = d ^ 1;
        for (int i = 0; i <= n; ++i) vis[i][0] = vis[i][1] = 0;
        for (int j = 0; j < cnt; ++j) {
            int i = pos[j] + (nd ? nx : -nx);
            if (i >= 0 && i <= n) vis[i][nd] = 1;
        }
        x = nx, d = nd;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}//每一层的方向已经固定了
//必须按照层模拟才能省掉数组的维度，否则会mle
