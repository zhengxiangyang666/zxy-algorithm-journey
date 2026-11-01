#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int p[MAXN], pos[MAXN], a[MAXN * 2];
i64 arr[MAXN * 2];
i64 segMax[MAXN << 2];
i64 addTag[MAXN << 2];

void up(int o) {
    segMax[o] = max(segMax[o << 1], segMax[o << 1 | 1]);
}

void lazy(int o, i64 v) {
    segMax[o] += v;
    addTag[o] += v;
}

void down(int o) {
    if (addTag[o] != 0) {
        lazy(o << 1, addTag[o]);
        lazy(o << 1 | 1, addTag[o]);
        addTag[o] = 0;
    }
}

void build(int l, int r, int o) {
    addTag[o] = 0;
    if (l == r) {
        segMax[o] = arr[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, o << 1);
    build(mid + 1, r, o << 1 | 1);
    up(o);
}

void addRange(int L, int R, i64 v, int l, int r, int o) {
    if (L > R) return;
    if (L <= l && r <= R) {
        lazy(o, v);
        return;
    }
    down(o);
    int mid = (l + r) >> 1;
    if (L <= mid) addRange(L, R, v, l, mid, o << 1);
    if (R > mid) addRange(L, R, v, mid + 1, r, o << 1 | 1);
    up(o);
}

i64 queryMax(int L, int R, int l, int r, int o) {
    if (L <= l && r <= R) return segMax[o];
    down(o);
    int mid = (l + r) >> 1;
    i64 ans = -(1LL << 60);
    if (L <= mid) ans = max(ans, queryMax(L, R, l, mid, o << 1));
    if (R > mid) ans = max(ans, queryMax(L, R, mid + 1, r, o << 1 | 1));
    return ans;
}

void setPoint(int pos, i64 val) {
    i64 cur = queryMax(pos, pos, 1, 2 * n, 1);
    addRange(pos, pos, val - cur, 1, 2 * n, 1);
}

int getpos(int u, int l) {
    int x = pos[u];
    if (x < l) x += n;
    return x;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        pos[p[i]] = i;
        a[i] = p[i];
        a[i + n] = p[i];
    }

    i64 e = 0;
    for (int i = 1; i <= n; ++i) {
        int v = a[i];
        int delta = 0;
        if (v > 1 && pos[v - 1] < i) ++delta;
        if (v < n && pos[v + 1] < i) ++delta;
        e += delta;
        arr[i] = i - e;
    }
    for (int i = n + 1; i <= 2 * n; ++i) arr[i] = 0;

    build(1, 2 * n, 1);

    int ans = 0;
    if (queryMax(1, n, 1, 2 * n, 1) <= 2) ++ans;

    for (int l = 2; l <= n; ++l) {
        int old_r = l + n - 2;
        int new_r = l + n - 1;

        int v = a[l - 1];
        for (int u : {v - 1, v + 1}) {
            if (u < 1 || u > n) continue;
            int x = getpos(u, l);
            if (x <= old_r) {
                addRange(x, old_r, 1, 1, 2 * n, 1);
            }
        }

        v = a[new_r];
        int delta = 0;
        for (int u : {v - 1, v + 1}) {
            if (u < 1 || u > n) continue;
            int x = getpos(u, l);
            if (l <= x && x <= new_r - 1) ++delta;
        }

        i64 f_prev = queryMax(new_r - 1, new_r - 1, 1, 2 * n, 1);
        i64 f_new = f_prev + 1 - delta;
        setPoint(new_r, f_new);

        i64 cur_max = queryMax(l, new_r, 1, 2 * n, 1);
        if (cur_max <= l + 1) ++ans;
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
