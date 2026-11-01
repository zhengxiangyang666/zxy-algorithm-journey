#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 n, k;
i64 p[100005], cnt[100005];
long double sc[50][50];
long double dp[50][50];
long double ksm(long double a, i64 p) {
    if (p == 0) return 1;
    long double tmp = ksm(a, p / 2);
    if (p & 1) return tmp * tmp * a;
    else return tmp * tmp;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (i64 i = 1; i <= n; i++) {
        cin >> p[i];
        cnt[p[i]]++;
    }
    for (i64 a = 0; a <= k; a++) {
        for (i64 b = 0; b <= k - a; b++) {
            long double fz = 0, fm = 0;
            for (i64 i = 0; i <= 100; i++) {
                if (!cnt[i]) continue;
                fz += cnt[i] * ksm(1.0L * i / 100, a + 1) * ksm(1 - 1.0L * i / 100, b);
                fm += cnt[i] * ksm(1.0L * i / 100, a) * ksm(1 - 1.0L * i / 100, b);
            }
            if (abs(fm) > 1e-9L) sc[a][b] = fz / fm;
        }
    }
    for (i64 a = 0; a <= k; a++) dp[a][k - a] = 1;
    for (i64 sum = k - 1; sum >= 0; sum--) {
        for (i64 a = 0; a <= sum; a++) {
            i64 b = sum - a;
            dp[a][b] = dp[a + 1][b] * sc[a][b] + dp[a][b + 1] * (1 - sc[a][b]);
            dp[a][b] = max(dp[a][b], sc[a][b] * dp[a + 1][b] * 2);
        }
    }
    cout << fixed << setprecision(6) << dp[0][0] * 1000 - 1000 << endl;
    return 0;
}
