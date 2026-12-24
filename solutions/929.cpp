#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005, MAXM = 305;
const i64 MOD = 998244353;
i64 g[MAXM][MAXM];
set<int> s;

void init(int n) {
    g[0][0] = 1;
    for (int j = 1; j <= 300; ++j) {
        g[0][j] = g[0][j - 1] * n % MOD;
    }
    for (int num = 1; num <= min(300, n); ++num) {
        for (int d = 1; d <= 300; ++d) {
            g[num][d] = ((i64)(n - num) * g[num][d - 1] + (i64)num * g[num - 1][d - 1]) % MOD;
        }
    }
}

void solve() {
    int n;
    cin >> n;
    init(n);
    vector<int> a(n + 1);

    for (int i = 0; i <= n; ++i) s.insert(i);
    s.insert(n + 1);

    int d = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] == -1) ++d;
        else s.erase(a[i]);

        if (d == 0) {
            cout << *s.begin() << ' ';
            continue;
        }

        i64 ans = 0;
        int cnt = 0;
        auto it = s.begin();
        while (it != s.end() && cnt <= d) {
            ans = (ans + g[cnt][d] * (*it)) % MOD;
            ++cnt;
            ++it;
        }
        cout << ans << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
