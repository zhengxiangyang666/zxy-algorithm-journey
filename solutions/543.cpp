#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100000 + 5;
int n, m;
vector<int> a;
vector<int> factor[MAXN];
int cnt[MAXN];
bool present[MAXN];
bool check(int x) {
    for (int i = 1; i <= m; ++i) cnt[i] = 0;
    int missing = m;
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j < n && a[j] - a[i] <= x) {
            for (int d : factor[a[j]]) {
                if (d > m) continue;
                if (cnt[d] == 0) missing--;
                cnt[d]++;
            }
            j++;
        }
        if (missing == 0) return true;
        for (int d : factor[a[i]]) {
            if (d > m) continue;
            cnt[d]--;
            if (cnt[d] == 0) missing++;
        }
    }
    return false;
}
void solve() {
    cin >> n >> m;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    for (int i = 0; i < n; ++i) factor[a[i]].clear();
    for (int i = 0; i < n; ++i) {
        int val = a[i];
        for (int d = 1; d * d <= val; ++d) {
            if (val % d == 0) {
                factor[val].push_back(d);
                if (d * d != val) factor[val].push_back(val / d);
            }
        }
    }
    for (int i = 1; i <= m; ++i) present[i] = false;
    for (int i = 0; i < n; ++i) {
        for (int d : factor[a[i]]) {
            if (d <= m) present[d] = true;
        }
    }
    for (int i = 1; i <= m; ++i) {
        if (!present[i]) {
            cout << -1 << endl;
            return;
        }
    }
    int l = 0, r = a.back() - a.front(), ans = -1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
