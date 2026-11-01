#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int n, k;
vector<pair<i64, i64>> x;
bool check(i64 mid) {
    vector<pair<i64, i64>> seg;
    for (int i = 0; i < n; i++) {
        i64 t = mid - x[i].second;
        if (t < 0) continue;
        i64 l = (i64)x[i].first - t;
        i64 r = (i64)x[i].first + t;
        seg.push_back({l, r});
    }
    sort(seg.begin(), seg.end());
    i64 curR = -1;
    for (auto &p : seg) {
        i64 l = p.first, r = p.second;
        if (l > curR + 1) return false;
        curR = max(curR, r);
        if (curR >= k) return true;
    }
    return curR >= k;
}
void solve() {
    cin >> n >> k;
    x.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i].second>>x[i].first;
    }
    sort(x.begin(), x.end());
    i64 l = 0, r = 4e18, ans = r;
    while (l <= r) {
        i64 mid = l + (r - l) / 2;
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
     solve();
    return 0;
}
