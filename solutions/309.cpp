#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
int n, m;
int a[N];
i64 s[N];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n + 1; ++i) s[i] = 0;
    for (int i = 1; i <= m; ++i) {
        cin >> a[i];
        ++s[a[i]];
    }
    for (int i = n; i >= 1; --i) s[i] += s[i + 1];

    i64 ans = 0;
    for (int i = 1; i < n; ++i) {
        int len1 = i, len2 = n - i;
        int e = max(len1, len2), f = min(len1, len2);
        ans += s[e] * (s[f] - 1);
    }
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


