#include <bits/stdc++.h>
using namespace std;

const int MAXN = 16;
const int MAXM = 10005;
int n, m;
int a[MAXN][MAXM];
int near[MAXN][MAXN];   // 最小列差
int cross[MAXN][MAXN];  // 最小跨列差
bool f[1<<MAXN][MAXN][MAXN];

bool check(int k) {
    memset(f, 0, sizeof(f));
    for (int i = 0; i < n; i++) {
        f[1<<i][i][i] = true;
    }

    int full = (1 << n) - 1;

    for (int mask = 1; mask <= full; mask++) {
        for (int start = 0; start < n; start++) {
            if (!(mask & (1 << start))) continue;
            for (int end = 0; end < n; end++) {
                if (!f[mask][start][end]) continue;
                for (int k = 0; k < n; k++) {
                    if (mask & (1 << k)) continue;
                    // 只有最小列差 >= k 才能相邻
                    if (near[end][k] >= k) {
                        f[mask | (1 << k)][start][k] = true;
                    }
                }
            }
        }
    }

    for (int start = 0; start < n; start++) {
        for (int end = 0; end < n; end++) {
            if (f[full][start][end] && cross[start][end] >= k) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &a[i][j]);

    // 预处理 near（最小列差）
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int mn = INT_MAX;
            for (int c = 0; c < m; c++) {
                mn = min(mn, abs(a[i][c] - a[j][c]));
            }
            near[i][j] = mn;
        }
    }

    // 预处理 cross（最小跨列差）
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int mn = INT_MAX;
            for (int c = 0; c < m-1; c++) {
                mn = min(mn, abs(a[j][c] - a[i][c+1]));
            }
            cross[i][j] = mn;
        }
    }

    int l = 0, r = 1e9;
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (check(mid)) l = mid;
        else r = mid - 1;
    }
    printf("%d\n", l);
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 16;
const int MAXM = 10005;

int n, m;
int a[MAXN][MAXM];
int near_min[MAXN][MAXN];
int cross_min[MAXN][MAXN];
int near_mask[MAXN];
int cross_mask[MAXN];
int dp[1 << MAXN][MAXN];

bool check(int k) {
    for (int i = 0; i < n; ++i) {
        near_mask[i] = 0;
        for (int j = 0; j < n; ++j) {
            if (near_min[i][j] >= k) near_mask[i] |= (1 << j);
        }
        cross_mask[i] = 0;
        for (int j = 0; j < n; ++j) {
            if (cross_min[i][j] >= k) cross_mask[i] |= (1 << j);
        }
    }

    memset(dp, 0, sizeof(dp));
    for (int i = 0; i < n; ++i) {
        dp[1 << i][i] = (1 << i);
    }

    int full = (1 << n) - 1;
    for (int mask = 1; mask <= full; ++mask) {
        for (int start = 0; start < n; ++start) {
            if (!(mask & (1 << start))) continue;
            int cur = dp[mask][start];
            if (cur == 0) continue;
            for (int kth = 0; kth < n; ++kth) {
                if (mask & (1 << kth)) continue;
                if (cur & near_mask[kth]) {
                    dp[mask | (1 << kth)][start] |= (1 << kth);
                }
            }
        }
    }

    for (int start = 0; start < n; ++start) {
        if (dp[full][start] & cross_mask[start]) {
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> a[i][j];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int mn = INT_MAX;
            for (int c = 0; c < m; ++c)
                mn = min(mn, abs(a[i][c] - a[j][c]));
            near_min[i][j] = mn;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int mn = INT_MAX;
            for (int c = 0; c < m - 1; ++c)
                mn = min(mn, abs(a[j][c] - a[i][c + 1]));
            cross_min[i][j] = mn;
        }
    }

    int l = 0, r = 1e9;
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (check(mid)) l = mid;
        else r = mid - 1;
    }
    cout << l << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
