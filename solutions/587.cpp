#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100010;
int n;
i64 a[MAXN], b[MAXN];

bool check(i64 now) {
    i64 c0 = 0, c1 = 0;
    bool flg = false;
    for (int i = 0; i < n; ++i) {
        if (a[i] >= now && b[i] >= now) {
            ++c1;
            flg = false;
        } else {
            if (a[i] < now && b[i] < now && !flg) {
                ++c0;
                flg = true;
            }
        }
    }
    return c0 < c1;
}

void solve() {
    cin >> n;
    i64 l = 0, r = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        r = max(r, a[i]);
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        r = max(r, b[i]);
    }

    i64 ans = 0;
    while (l <= r) {
        i64 mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans << endl;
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
