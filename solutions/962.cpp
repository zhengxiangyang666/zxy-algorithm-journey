#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 1000000007;
const int MAXN = 305;

int n, q;
string s;
int dp[MAXN][MAXN][MAXN][3];
i64 ways[MAXN][MAXN];
i64 rowPrefix[MAXN][MAXN];

int typeOf(char c) {
    if (c == 'a') return 0;
    if (c == 'b') return 1;
    return 2;
}

void solve() {
    cin >> n >> q >> s;

    int qm = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == '?') qm++;

    // 第 0 位
    if (s[0] == '?') {
        for (int c = 0; c < 3; c++)
            dp[0][c == 0][c == 1][c] = 1;
    } else {
        dp[0][0][0][typeOf(s[0])] = 1;
    }

    // 逐位转移
    for (int i = 1; i < n; i++) {
        bool fixed = (s[i] != '?');
        int only = fixed ? typeOf(s[i]) : -1;

        for (int usedA = 0; usedA <= qm; usedA++) {
            for (int usedB = 0; usedA + usedB <= qm; usedB++) {
                i64 total = 0;
                for (int last = 0; last < 3; last++)
                    total = (total + dp[i - 1][usedA][usedB][last]) % MOD;

                for (int cur = 0; cur < 3; cur++) {
                    if (fixed && cur != only) continue;
                    i64 val = (total - dp[i - 1][usedA][usedB][cur] + MOD) % MOD;
                    int nextA = usedA + (!fixed && cur == 0);
                    int nextB = usedB + (!fixed && cur == 1);
                    dp[i][nextA][nextB][cur] = (dp[i][nextA][nextB][cur] + val) % MOD;
                }
            }
        }
    }

    // 汇总：每种 (a 用量, b 用量) 的合法方案数（c 用量 = qm - a - b）
    for (int usedA = 0; usedA <= qm; usedA++)
        for (int usedB = 0; usedA + usedB <= qm; usedB++) {
            i64 sum = 0;
            for (int last = 0; last < 3; last++)
                sum = (sum + dp[n - 1][usedA][usedB][last]) % MOD;
            ways[usedA][usedB] = sum;
        }

    // 对 b 方向做前缀和，方便按区间求和
    for (int usedA = 0; usedA <= qm; usedA++) {
        i64 run = 0;
        for (int usedB = 0; usedB <= qm; usedB++) {
            run = (run + ways[usedA][usedB]) % MOD;
            rowPrefix[usedA][usedB] = run;
        }
    }

    // 回答询问
    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;
        if (x > qm) x = qm;
        if (y > qm) y = qm;
        int needAB = qm - z;          // c 用量 <= z 等价于 a+b >= qm - z
        if (needAB < 0) needAB = 0;

        i64 ans = 0;
        for (int usedA = 0; usedA <= x; usedA++) {
            int hiB = min(y, qm - usedA);
            int loB = max(0, needAB - usedA);
            if (loB > hiB) continue;
            i64 sum = rowPrefix[usedA][hiB];
            if (loB > 0) sum -= rowPrefix[usedA][loB - 1];
            ans = (ans + sum + MOD) % MOD;
        }
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
