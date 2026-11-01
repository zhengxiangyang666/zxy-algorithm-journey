#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;
    int tot = (1 << n) - 1;
    vector<int> a(tot + 1, 0), ans(tot + 1, 0);
    int xr = 0;

    for (int i = 1; i <= tot; ++i) {
        a[i] = s[i - 1] - '0';
        if (a[i]) xr ^= i;
    }

    if (xr) a[xr] ^= 1;

    for (int i = n; i >= 1; --i) {
        int l = 1 << (i - 1);
        int r = (1 << i) - 1;
        int cur = 0;
        for (int k = l; k <= r; ++k) {
            if (!a[k]) continue;
            if (cur == 0) cur = k;
            else {
                ans[cur] = k;
                a[cur] = 0;
                a[k] = 0;
                a[cur ^ k] ^= 1;
                cur = 0;
            }
        }
    }

    for (int i = 1; i <= tot; ++i) {
        cout << ans[i] << (i == tot ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
