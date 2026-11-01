#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200010;
int a[MAXN];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    int mx1 = 1e9, mx2 = 1e9;
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (mx1 < mx2) swap(mx1, mx2);
        if (a[i] > mx1) {
            mx2 = a[i];
            ++ans;
        } else if (a[i] > mx2) {
            mx1 = a[i];
        } else {
            mx2 = a[i];
        }
    }

    cout << ans << '\n';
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
