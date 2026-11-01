#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
vector<int> d[MAXN + 1];   // 0..MAXN，原来 d[MAXN] 会在 j==MAXN 时越界

void solve() {
    int n; cin >> n;
    vector<int> a(n); int mx = 1;
    for (int &v : a) { cin >> v; mx = max(mx, v); }
    vector<int> f(mx + 1, 0);
    int ans = 0;
    int old = 0;            // 上一轮整除全体的最大约数(=上一轮 gcd)
    for (int i = 1; i <= n; ++i) {
        int x = a[i - 1];
        if (i >= 2 && x % old != 0) ans = max(ans, i - 1);   // 补漏：上轮全体约数本轮断了
        int ng = 0;                                           // 本轮 gcd
        for (int t : d[x]) {
            ++f[t];
            if (f[t] != i) ans = max(ans, f[t]);
            if (f[t] == i) ng = max(ng, t);
        }
        old = ng;
        cout << ans << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    for (int i = 1; i <= MAXN; ++i)
        for (int j = i; j <= MAXN; j += i) d[j].push_back(i);
    int T; cin >> T; while (T--) solve();
    return 0;
}
