#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXM = 10;
const int INF = 2e9;

int n, m, k;
int a[100005], b[MAXM];
int pre[1 << MAXM];

int popcnt(int x) {
    int cnt = 0;
    while (x) {
        cnt += x & 1;
        x >>= 1;
    }
    return cnt;
}

bool cmp(int x, int y) {
    return x > y;
}

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];

    for (int S = 1; S < (1 << m); S++) {
        pre[S] = INT_MAX;
        for (int j = 0; j < m; j++) {
            if (S & (1 << j)) {
                pre[S] &= b[j];
            }
        }
    }

    vector<int> gains;
    gains.reserve(n * m);

    for (int i = 1; i <= n; i++) {
        vector<int> best(m + 1, INF);
        best[0] = a[i];

        for (int S = 1; S < (1 << m); S++) {
            int cnt = popcnt(S);
            int val = a[i] & pre[S];
            best[cnt] = min(best[cnt], val);
        }

        for (int t = 1; t <= m; t++) {
            gains.push_back(best[t - 1] - best[t]);
        }
    }

    sort(gains.begin(), gains.end(), cmp);

    i64 ans = 0;
    for (int i = 1; i <= n; i++) ans += a[i];

    int limit = min(k, (int)gains.size());
    for (int i = 0; i < limit; i++) {
        ans -= gains[i];
    }

    cout << ans << endl;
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
