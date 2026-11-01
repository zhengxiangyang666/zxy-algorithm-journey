#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 2e5 + 5;
int T, n, a[N];

bool check(int x) {
    int val = a[1] + x, cnt = 1;
    for (int i = 2; i <= n; ++i)
        if (abs(val - a[i]) > x) {
            val = a[i] + x;
            ++cnt;
            if (cnt > 3) return false;
        }
    return true;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a + 1, a + n + 1);
    int l = 0, r = 1e9, ans = r;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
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
    cin.tie(nullptr), cout.tie(nullptr);
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
