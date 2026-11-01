#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100001;
int a[MAXN];
int segMax[MAXN << 2], segMin[MAXN << 2];
void up(int i) {
    segMax[i] = max(segMax[i << 1], segMax[i << 1 | 1]);
    segMin[i] = min(segMin[i << 1], segMin[i << 1 | 1]);
}
void build(int l, int r, int i) {
    if (l == r) {
        segMax[i] = a[l];
        segMin[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}
pair<int, int> queryMaxMin(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return { segMax[i], segMin[i] };
    int mid = (l + r) >> 1;
    int mx = -1e9, mn = 1e9;
    if (ql <= mid) {
        auto res = queryMaxMin(ql, qr, l, mid, i << 1);
        mx = max(mx, res.first);
        mn = min(mn, res.second);
    }
    if (qr > mid) {
        auto res = queryMaxMin(ql, qr, mid + 1, r, i << 1 | 1);
        mx = max(mx, res.first);
        mn = min(mn, res.second);
    }
    return { mx, mn };
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    build(1, n, 1);
 int maxLen = n / 2;
    for (int len = maxLen; len >= 1; --len) {
        vector<int> cnt(n + 1, 0);
        vector<char> vis(n + 2, 0);
        int ty = 0;
        for (int i = 1; i <= len; ++i) {
            if (cnt[a[i]] == 0) ++ty;
            ++cnt[a[i]];
        }
     int total = n - len + 1;
        for (int l = 1; l <= total; ++l) {
            auto [mx, mn] = queryMaxMin(l, l + len - 1, 1, n, 1);
            if (ty == len && mx - mn == len - 1) {
                vis[mn] = 1;
            }
            if (l + len <= n) {
                int out = a[l];
                --cnt[out];
                if (cnt[out] == 0) --ty;

                int in = a[l + len];
                if (cnt[in] == 0) ++ty;
                ++cnt[in];
            }
        }
        bool ok = false;
        for (int v = 1; v + len <= n; ++v) {
            if (vis[v] && vis[v + len]) {
                ok = true;
                break;
            }
        }
        if (ok) {
            cout << len << endl;
            return;
        }
    }
    cout << 0 << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
