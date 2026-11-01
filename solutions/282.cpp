#include<bits/stdc++.h>
using namespace std;
using i64 = long long;

int T, n, p[500005];
i64 dp[500005];

void solve() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &p[i]);
    
    for (int i = 1; i <= n; ++i) dp[i] = 1;
    if (p[2] < p[1]) dp[2] = 3;
    else dp[2] = 2;
    
    i64 ans = dp[1] + dp[2];
    for (int i = 3, k; i <= n; ++i) {
        if (p[i-1] > p[i]) k = i-1;
        else k = i-2, dp[i]++;
        dp[i] += dp[k] + k;
        ans += dp[i];
    }
    printf("%lld\n", ans);
}

int main() {
    scanf("%d", &T);
    while (T--) solve();
    return 0;
}
