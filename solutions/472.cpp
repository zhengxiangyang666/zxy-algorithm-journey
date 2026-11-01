#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
bool check(int k, int n, const vector<pair<int,int>>& segs, const vector<int>& firstPos) {
    vector<int> pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        pref[i] = pref[i - 1] + (firstPos[i] <= k);
    }
    for (auto &p : segs) {
        int l = p.first, r = p.second;
        int cnt = pref[r] - pref[l - 1];
        int len = r - l + 1;
        if (cnt * 2 > len) return true;
    }
    return false;
}
void solve() {
    int n, m, q;
    cin >> n >> m;
    vector<pair<int,int>> segs(m);
    for (int i = 0; i < m; ++i) cin >> segs[i].first >> segs[i].second;
    cin >> q;
    vector<int> firstPos(n + 1, 1e9);
    for (int i = 1; i <= q; ++i) {
        int x;
        cin >> x;
        if (firstPos[x] == 1e9) firstPos[x] = i;
    }
    if (!check(q, n, segs, firstPos)) {
        cout << -1 << '\n';
        return;
    }
    int lo = 1, hi = q;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (check(mid, n, segs, firstPos)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
