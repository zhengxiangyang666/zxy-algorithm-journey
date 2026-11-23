#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

const int MAXN = 55;
const i64 INF = 1e18;

int n, k;
string s, t;
i64 w[MAXN][MAXN];
i64 lx[MAXN], ly[MAXN], slack[MAXN];
int match[MAXN];
bool visx[MAXN], visy[MAXN];

int id(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a' + 1;
    return c - 'A' + 27;
}

bool dfs(int u) {
    visx[u] = true;
    for (int v = 1; v <= 52; v++) {
        if (visy[v]) continue;
        i64 gap = lx[u] + ly[v] - w[u][v];
        if (gap == 0) {
            visy[v] = true;
            if (!match[v] || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        } else if (gap < slack[v]) slack[v] = gap;
    }
    return false;
}

void solve() {
    cin >> n >> k;
    cin >> s >> t;
    for (int i = 0; i < n; i++) w[id(s[i])][id(t[i])]++;
    for (int i = 1; i <= 52; i++) {
        lx[i] = 0;
        for (int j = 1; j <= 52; j++) lx[i] = max(lx[i], w[i][j]);
    }
    for (int i = 1; i <= 52; i++) {
        for (int j = 1; j <= 52; j++) slack[j] = INF;
        while (true) {
            memset(visx, 0, sizeof(visx));
            memset(visy, 0, sizeof(visy));
            if (dfs(i)) break;
            i64 d = INF;
            for (int j = 1; j <= 52; j++)
                if (!visy[j] && slack[j] < d) d = slack[j];
            for (int j = 1; j <= 52; j++)
                if (visx[j]) lx[j] -= d;
            for (int j = 1; j <= 52; j++) {
                if (visy[j]) ly[j] += d;
                else slack[j] -= d;
            }
        }
    }
    i64 ans = 0;
    for (int j = 1; j <= 52; j++)
        if (match[j]) ans += w[match[j]][j];
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
