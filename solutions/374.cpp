#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 n, m;
    cin >> n >> m;
    i64 ans = 0;
    for (i64 i = 1; i <= m; ++i) {
        if (n < (i - 1) * i) break;
        ans += (n - (i - 1) * i) / (i * i) + 1;
    }
    cout << ans - 1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
