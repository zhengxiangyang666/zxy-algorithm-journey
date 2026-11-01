#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXR = 2023;
i64 dp[MAXR + 1][MAXR + 1];

void pre() {
    dp[1][1] = 1;
    int sum = 1;
    for (int i = 2; i <= MAXR; i++) {
        sum += i - 1;
        dp[i][1] = dp[i - 1][1] + 1LL * sum * sum;
    }
    sum = 1;
    for (int i = 2; i <= MAXR; i++) {
        sum += i - 1;
        int last = sum + i - 1;
        dp[i][i] = dp[i - 1][i - 1] + 1LL * last * last;
    }
    for (int i = 3; i <= MAXR; i++) {
        int first = (i - 1) * i / 2 + 1;
        for (int j = 2; j < i; j++) {
            dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j] + 1LL * (first + j - 1) * (first + j - 1) - dp[i - 2][j - 1];
        }
    }
}

void solve() {
    i64 n;
    cin >> n;
    i64 num = n * n;
    // 防止超出金字塔最大编号导致越界
    if (num > 1LL * MAXR * (MAXR + 1) / 2) {
        cout << 0 << endl;
        return;
    }
    int r = 1;
    while (1LL * r * (r + 1) / 2 < num) r++;
    i64 c = num - 1LL * r * (r - 1) / 2;
    cout << dp[r][c] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    pre();
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
