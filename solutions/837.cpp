#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int seg[MAXN << 2];

void build(int o, int l, int r) {
    seg[o] = r - l + 1;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
}

void add(int o, int l, int r, int pos, int delta) {
    seg[o] += delta;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid) add(o << 1, l, mid, pos, delta);
    else add(o << 1 | 1, mid + 1, r, pos, delta);
}

int querySum(int o, int l, int r, int L, int R) {
    if (L <= l && r <= R) return seg[o];
    int mid = (l + r) >> 1;
    int res = 0;
    if (L <= mid) res += querySum(o << 1, l, mid, L, R);
    if (R > mid) res += querySum(o << 1 | 1, mid + 1, r, L, R);
    return res;
}

int findKth(int o, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (seg[o << 1] >= k) return findKth(o << 1, l, mid, k);
    return findKth(o << 1 | 1, mid + 1, r, k - seg[o << 1]);
}

int queryGreater(int x) {
    if (x >= n) return 0;
    return querySum(1, 1, n, x + 1, n);
}

void solve() {
    cin >> n;
    vector<char> type(n + 1);
    vector<int> val(n + 1), ans(n + 1);
    vector<int> s;

    for (int i = 1; i <= n; i++) {
        cin >> type[i] >> val[i];
        if (type[i] == 's') s.push_back(i);
    }

    build(1, 1, n);

    for (int idx = (int)s.size() - 1; idx >= 0; idx--) {
        int i = s[idx];
        int l = (idx > 0 ? s[idx - 1] : 0);
        i64 delta = val[i] - (l ? val[l] : 0);

        i64 known = 0;
        vector<int> temp;
        for (int j = i - 1; j > l; j--) {
            known += queryGreater(val[j]);
            add(1, 1, n, val[j], -1);   // 删除
            temp.push_back(val[j]);
        }
        // 恢复
        for (int v : temp) {
            add(1, 1, n, v, 1);
        }

        i64 need = delta - known;

        int lo = 1, hi = n, res = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            int now = findKth(1, 1, n, mid);
            if (queryGreater(now) >= need) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        ans[i] = findKth(1, 1, n, res);
        add(1, 1, n, ans[i], -1);
    }

    for (int i = n; i >= 1; i--) {
        if (type[i] == 'p') ans[i] = val[i];
    }

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " \n"[i == n];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
