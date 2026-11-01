#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
i64 b[MAXN], preL[MAXN], sufR[MAXN];
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> b[i];
    preL[0] = -1e9;
    for (int i = 1; i <= n; ++i) preL[i] = max(preL[i - 1], b[i] + i);
    sufR[n + 1] = -1e9;
    for (int i = n; i >= 1; --i) sufR[i] = max(sufR[i + 1], b[i] - i);
    i64 ans = -1e9;
    for (int i = 2; i <= n - 1; ++i) ans = max(ans, preL[i - 1] + b[i] + sufR[i + 1]);
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
