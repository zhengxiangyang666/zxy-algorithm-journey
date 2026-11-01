#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;
const int MAXM = 505;

int m, n;
i64 r[MAXN][MAXM];
int id[MAXN];
i64 f[MAXN];
bitset<MAXN> now, b[MAXN];
int c;

bool cmp(int i, int j) {
    return r[i][c] < r[j][c];
}

void solve() {
    cin >> m >> n;

    for (int i = 1; i <= n; ++i) {
        id[i] = i;
        b[i].set();
    }

    for (int j = 0; j <= m; ++j) {
        for (int i = 1; i <= n; ++i) {
            cin >> r[i][j];
        }
    }

    for (int k = 1; k <= m; ++k) {
        now.reset();
        now[0] = 1;
        c = k;
        sort(id + 1, id + n + 1, cmp);

        for (int i = 1; i <= n; ) {
            int j = i;
            while (j < n && r[id[j + 1]][k] == r[id[i]][k]) ++j;
            for (int l = i; l <= j; ++l) b[id[l]] &= now;
            for (int l = i; l <= j; ++l) now[id[l]] = 1;
            i = j + 1;
        }
    }

    c = 1;
    sort(id + 1, id + n + 1, cmp);
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        f[i] = r[id[i]][0];
        for (int j = 1; j < i; ++j) {
            if (b[id[i]][id[j]]) {
                f[i] = max(f[i], f[j] + r[id[i]][0]);
            }
        }
        ans = max(ans, f[i]);
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
