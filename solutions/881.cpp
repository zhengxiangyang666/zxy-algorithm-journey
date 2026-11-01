#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

int getId(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return 10 + c - 'A';
    return 36 + c - 'a';
}

int getMask(int id) {
    if (id < 10) return 4;
    if (id < 36) return 1;
    return 2;
}

i64 dp[2][62][8];

void clearDP() {
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 62; ++j)
            for (int k = 0; k < 8; ++k)
                dp[i][j][k] = 0;
}

void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<vector<int>> allow(n);
    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '?') {
            for (int id = 0; id < 62; ++id) allow[i].push_back(id);
        } else if (c >= '0' && c <= '9') {
            allow[i].push_back(getId(c));
        } else if (c >= 'A' && c <= 'Z') {
            allow[i].push_back(getId(c));
        } else {
            allow[i].push_back(getId(c));
            allow[i].push_back(getId(c - 'a' + 'A'));
        }
    }

    clearDP();

    int now = 0;
    for (int id : allow[0]) {
        int m = getMask(id);
        dp[now][id][m] = 1;
    }

    for (int i = 1; i < n; ++i) {
        int nxt = now ^ 1;
        for (int j = 0; j < 62; ++j)
            for (int k = 0; k < 8; ++k)
                dp[nxt][j][k] = 0;

        for (int prev = 0; prev < 62; ++prev) {
            for (int mask = 0; mask < 8; ++mask) {
                if (dp[now][prev][mask] == 0) continue;
                for (int cur : allow[i]) {
                    if (cur == prev) continue;
                    int nmask = mask | getMask(cur);
                    dp[nxt][cur][nmask] = (dp[nxt][cur][nmask] + dp[now][prev][mask]) % MOD;
                }
            }
        }
        now = nxt;
    }

    i64 ans = 0;
    for (int c = 0; c < 62; ++c) {
        ans = (ans + dp[now][c][7]) % MOD;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

int getId(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return 10 + c - 'A';
    return 36 + c - 'a';
}

int getMask(int id) {
    if (id < 10) return 4;
    if (id < 36) return 1;
    return 2;
}

i64 dp[2][62][8];
i64 sum[2][8];

void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<vector<int>> allow(n);
    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '?') {
            for (int id = 0; id < 62; ++id) allow[i].push_back(id);
        } else if (c >= '0' && c <= '9') {
            allow[i].push_back(getId(c));
        } else if (c >= 'A' && c <= 'Z') {
            allow[i].push_back(getId(c));
        } else {
            allow[i].push_back(getId(c));
            allow[i].push_back(getId(c - 'a' + 'A'));
        }
    }

    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 62; ++j)
            for (int k = 0; k < 8; ++k)
                dp[i][j][k] = 0;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 8; ++j)
            sum[i][j] = 0;

    int now = 0;
    for (int id : allow[0]) {
        int m = getMask(id);
        dp[now][id][m] = 1;
        sum[now][m] = (sum[now][m] + 1) % MOD;
    }

    for (int i = 1; i < n; ++i) {
        int nxt = now ^ 1;

        for (int j = 0; j < 62; ++j)
            for (int k = 0; k < 8; ++k)
                dp[nxt][j][k] = 0;
        for (int j = 0; j < 8; ++j)
            sum[nxt][j] = 0;

        for (int cur : allow[i]) {
            int m_cur = getMask(cur);
            for (int mask = 0; mask < 8; ++mask) {
                i64 val = (sum[now][mask] - dp[now][cur][mask] + MOD) % MOD;
                if (val == 0) continue;
                int nmask = mask | m_cur;
                dp[nxt][cur][nmask] = (dp[nxt][cur][nmask] + val) % MOD;
                sum[nxt][nmask] = (sum[nxt][nmask] + val) % MOD;
            }
        }
        now = nxt;
    }

    cout << sum[now][7] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
