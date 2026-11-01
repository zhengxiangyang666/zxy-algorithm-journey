#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2001;
char s[MAXN];
int dp[MAXN][MAXN];

int comb(char x, char y) {
    if (x > y) return 1;
    if (x < y) return -1;
    return 0;
}

void solve() {
    string str;
    cin >> str;
    int n = (int)str.size();
    for (int i = 1; i <= n; ++i) s[i] = str[i - 1];

    for (int i = 1; i < n; ++i) {
        dp[i][i + 1] = (s[i] == s[i + 1]) ? 0 : 1;
    }

    for (int len = 4; len <= n; len += 2) {
        for (int l = 1, r = len; r <= n; ++l, ++r) {
            dp[l][r] = -1;
            int f1 = dp[l + 2][r] == 0 ? comb(s[l], s[l + 1]) : dp[l + 2][r];
            int f2 = dp[l + 1][r - 1] == 0 ? comb(s[l], s[r]) : dp[l + 1][r - 1];
            int f3 = dp[l][r - 2] == 0 ? comb(s[r], s[r - 1]) : dp[l][r - 2];
            int f4 = dp[l + 1][r - 1] == 0 ? comb(s[r], s[l]) : dp[l + 1][r - 1];
            dp[l][r] = max(min(f1, f2), min(f3, f4));
        }
    }

    if (dp[1][n] == 1) cout << "Alice" << endl;
    else if (dp[1][n] == 0) cout << "Draw" << endl;
    else cout << "Bob" << endl;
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
