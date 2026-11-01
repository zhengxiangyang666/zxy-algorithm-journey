#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;
vector<int> a, b;

bool check2(int mid, int limit) {
    for (int i = 1; i <= mid; ++i) {
        if (b[n - mid + i] - a[i] < limit) return false;
    }
    return true;
}

bool check3(int len, int limit) {
    for (int i = len + 1; i <= n; ++i) {
        if (a[i] - b[i - len] < limit) return false;
    }
    return true;
}

bool check1(int x) {
    int l = 0, r = n, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check2(mid, x)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return check3(ans, x);
}

void solve() {
    cin >> n;
    a.resize(n + 1);
    b.resize(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    sort(a.begin() + 1, a.end());
    sort(b.begin() + 1, b.end());

    int l = 0, r = 1e9, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check1(mid)) {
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
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
