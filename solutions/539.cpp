#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
i64 arr[MAXN];
i64 segMax[MAXN << 2];
i64 addTag[MAXN << 2];

void up(int i) {
    segMax[i] = max(segMax[i << 1], segMax[i << 1 | 1]);
}

void lazy(int i, i64 v) {
    segMax[i] += v;
    addTag[i] += v;
}

void down(int i) {
    if (addTag[i] != 0) {
        lazy(i << 1, addTag[i]);
        lazy(i << 1 | 1, addTag[i]);
        addTag[i] = 0;
    }
}

void build(int l, int r, int i) {
    addTag[i] = 0;
    if (l == r) {
        segMax[i] = arr[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void addRange(int jobl, int jobr, i64 jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv);
        return;
    }
    down(i);
    int mid = (l + r) >> 1;
    if (jobl <= mid) addRange(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

i64 queryMax(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return segMax[i];
    down(i);
    int mid = (l + r) >> 1;
    i64 ans = -1e18;
    if (jobl <= mid) ans = max(ans, queryMax(jobl, jobr, l, mid, i << 1));
    if (jobr > mid) ans = max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
    return ans;
}

int a[MAXN], b[MAXN];

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    map<int, int> cnt;
    for (int i = 1; i <= m; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    for (int i = 1; i <= n; ++i) {
        if (b[i] > a[i]) {
            cout << "NO" << endl;
            return;
        }
    }

    for (int i = 1; i <= n; ++i) arr[i] = b[i];
    build(1, n, 1);

    map<int, vector<int>> pos;
    for (int i = 1; i <= n; ++i) {
        if (b[i] < a[i]) {
            pos[b[i]].push_back(i);
        }
    }

    for (auto &p : pos) {
        int v = p.first;
        vector<int> &vec = p.second;
        int need = 1;
        for (int i = 1; i < (int)vec.size(); ++i) {
            int l = vec[i - 1], r = vec[i];
            if (queryMax(l, r, 1, n, 1) > v) need++;
        }
        if (cnt[v] < need) {
            cout << "NO" << endl;
            return;
        }
    }
    cout << "YES" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
