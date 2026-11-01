#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 105;
int n;
char c[MAXN][MAXN];

void solve() {
    cin >> n;
    int S = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> c[i][j];
            if (c[i][j] == '#') ++S;
        }
    }
    if (S == 0 || n == 1) {
        cout << "YES\n";
        return;
    }

    // 2x2 方块
    for (int i = 2; i <= n; ++i) {
        for (int j = 2; j <= n; ++j) {
            int s = (c[i - 1][j - 1] == '#') + (c[i - 1][j] == '#')
                  + (c[i][j - 1] == '#') + (c[i][j] == '#');
            if (S == s) {
                cout << "YES\n";
                return;
            }
        }
    }

    // 两条向右下的斜线（坐标差为定值）
    for (int diff = 1 - n; diff <= n - 2; ++diff) {
        int s = 0;
        for (int j = 1; j <= n; ++j) {
            int col = j + diff;
            if (col >= 1 && col <= n) s += (c[j][col] == '#');
        }
        for (int j = 1; j <= n; ++j) {
            int col = j + diff + 1;
            if (col >= 1 && col <= n) s += (c[j][col] == '#');
        }
        if (S == s) {
            cout << "YES\n";
            return;
        }
    }

    // 两条向左下的斜线（坐标和为定值）
    for (int sum = 2; sum <= n + n - 1; ++sum) {
        int s = 0;
        for (int j = 1; j <= n; ++j) {
            int col = sum - j;
            if (col >= 1 && col <= n) s += (c[j][col] == '#');
        }
        for (int j = 1; j <= n; ++j) {
            int col = sum - j + 1;
            if (col >= 1 && col <= n) s += (c[j][col] == '#');
        }
        if (S == s) {
            cout << "YES\n";
            return;
        }
    }

    cout << "NO\n";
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
