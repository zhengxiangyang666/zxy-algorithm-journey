#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int a[MAXN], b[MAXN];

bool check(int k, int n) {
    int L = 0, R = 0;
    for (int i = 1; i <= n; ++i) {
        L -= k;
        R += k;
        if (L > b[i] || R < a[i]) return false;
        L = max(L, a[i]);
        R = min(R, b[i]);
    }
    return true;
}

void solve() {
    int n;
    cin >> n;
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i];
        r = max(r, b[i]);
    }
    l = a[1];

    int ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid, n)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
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
