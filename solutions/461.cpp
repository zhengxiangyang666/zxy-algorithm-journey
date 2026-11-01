#include <iostream>
#include <algorithm>
using namespace std;

using i64 = long long;

int n, k;
int a[1010];

bool check(i64 mid) {
    for (int i = 1; i < n; ++i) {
        i64 cnt = 0;
        i64 need = mid;
        for (int j = i; j < n; ++j) {
            if (j == n - 1 && need > a[j] && need > a[j + 1] + 1) {
                cnt = 1e18;
                break;
            }
            if (need <= a[j]) break;
            cnt += need - a[j];
            need--;
        }
        if (cnt <= k) return true;
    }
    return false;
}

void solve() {
    cin >> n >> k;
    int maxx = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] > maxx) maxx = a[i];
    }

    i64 l = maxx + 1LL, r = 1e18, mid, ans = maxx;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) solve();
}
