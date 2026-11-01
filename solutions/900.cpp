#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 1005;   // 改为整数

int mp[MAXN][MAXN];
int r, c, x;
int q;
i64 dist[MAXN][MAXN];

i64 qpow(int x, int k) {
    i64 now = x;
    i64 ans = 1;
    while (k) {
        if (k & 1) ans *= now;
        now *= now;
        k >>= 1;
    }
    return ans;
}

void solve() {
    cin >> r >> c >> x;
    for (int i = 1; i <= r; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < s.length(); j++) mp[i][j + 1] = s[j] - '0';
    }

    bool flag = false;
    for (int i = 1; i < r; i++) {
        for (int j = 1; j < c; j++) {
            i64 val = qpow((mp[i][j] - mp[i][j + 1]), x)
                    + qpow((mp[i][j + 1] - mp[i + 1][j + 1]), x)
                    + qpow((mp[i + 1][j + 1] - mp[i + 1][j]), x)
                    + qpow((mp[i + 1][j] - mp[i][j]), x);
            if (val != 0) {
                flag = true;
                break;
            }
        }
    }

    dist[1][1] = 0;
    for (int j = 2; j <= c; j++)
        dist[1][j] = dist[1][j - 1] + qpow((mp[1][j - 1] - mp[1][j]), x);

    for (int i = 2; i <= r; i++)
        dist[i][1] = dist[i - 1][1] + qpow((mp[i - 1][1] - mp[i][1]), x);

    for (int i = 2; i <= r; i++) {
        for (int j = 2; j <= c; j++) {
            dist[i][j] = max(dist[i - 1][j] + qpow(mp[i - 1][j] - mp[i][j], x),
                             dist[i][j - 1] + qpow(mp[i][j - 1] - mp[i][j], x));
        }
    }

    cin >> q;
    while (q--) {
        int sx, sy, es, ey;
        cin >> sx >> sy >> es >> ey;
        if (flag) {
            cout << "INVALID" << endl;
        } else {
            cout << dist[es][ey] - dist[sx][sy] << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
