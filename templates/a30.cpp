单点查询，单点修改
开23倍的maxn就行了
nt n, m;
int arr[MAXN];
int root[MAXN];
int l[MAXT], r[MAXT], val[MAXT];
int tot;
int build(int L, int R) {
    int rt = ++tot;
    if (L == R) {
        val[rt] = arr[L];
    } else {
        int mid = (L + R) >> 1;
        l[rt] = build(L, mid);
        r[rt] = build(mid + 1, R);
    }
    return rt;
}
int update(int pos, int v, int L, int R, int rt) {
    int cur = ++tot;
    l[cur] = l[rt];
    r[cur] = r[rt];
    val[cur] = val[rt];
    if (L == R) {
        val[cur] = v;
    } else {
        int mid = (L + R) >> 1;
        if (pos <= mid) {
            l[cur] = update(pos, v, L, mid, l[rt]);
        } else {
            r[cur] = update(pos, v, mid + 1, R, r[rt]);
        }
    }
    return cur;
int query(int pos, int L, int R, int rt) {
    if (L == R) return val[rt];
    int mid = (L + R) >> 1;
    if (pos <= mid) return query(pos, L, mid, l[rt]);
    else return query(pos, mid + 1, R, r[rt]);
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    root[0] = build(1, n);
    for (int i = 1; i <= m; ++i) {
        int version, op, x, y;
        cin >> version >> op >> x;
        if (op == 1) {
            cin >> y;
            root[i] = update(x, y, 1, n, root[version]);
        } else {
            root[i] = root[version];
            cout << query(x, 1, n, root[i]) << '\n';
        }
    }
}

范围查找，范围修改#include <bits/stdc++.h> int MAXN = 100001;
const int MAXT = MAXN * 70;
int n, m, curT;
int arr[MAXN];
int root[MAXN];
int l[MAXT], r[MAXT];
i64 sum[MAXT], addTag[MAXT];
int cnt;
int clone(int i) {
    int rt = ++cnt;
    l[rt] = l[i];
    r[rt] = r[i];
    sum[rt] = sum[i];
    addTag[rt] = addTag[i];
    return rt;
}
void pushUp(int i) {
    sum[i] = sum[l[i]] + sum[r[i]];
}
void apply(int i, i64 v, int len) {
    sum[i] += v * len;
    addTag[i] += v;
}
void pushDown(int i, int ln, int rn) {
    if (addTag[i] != 0) {
        l[i] = clone(l[i]);
        r[i] = clone(r[i]);
        apply(l[i], addTag[i], ln);
        apply(r[i], addTag[i], rn);
        addTag[i] = 0;
    }
}
int build(int L, int R) {
    int rt = ++cnt;
    addTag[rt] = 0;
    if (L == R) {
        sum[rt] = arr[L];
    } else {
        int mid = (L + R) >> 1;
        l[rt] = build(L, mid);
        r[rt] = build(mid + 1, R);
        pushUp(rt);
    }
    return rt;
int addRange(int ql, int qr, i64 v, int L, int R, int i) {
    int rt = clone(i);
    if (ql <= L && R <= qr) {
        apply(rt, v, R - L + 1);
    } else {
        int mid = (L + R) >> 1;
        pushDown(rt, mid - L + 1, R - mid);
        if (ql <= mid) {
            l[rt] = addRange(ql, qr, v, L, mid, l[rt]);
        }
        if (qr > mid) {
            r[rt] = addRange(ql, qr, v, mid + 1, R, r[rt]);
        }
        pushUp(rt);
    }
    return rt;
}
i64 queryRange(int ql, int qr, int L, int R, int i) {
    if (ql <= L && R <= qr) {
        return sum[i];
    }
    int mid = (L + R) >> 1;
    pushDown(i, mid - L + 1, R - mid);
    i64 ans = 0;
    if (ql <= mid) {
        ans += queryRange(ql, qr, L, mid, l[i]);
    }
    if (qr > mid) {
        ans += queryRange(ql, qr, mid + 1, R, r[i]);
    }
    return ans;
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    root[0] = build(1, n);
    curT = 0;
    string op;
    for (int i = 1; i <= m; ++i) {
        cin >> op;
        if (op == "C") {
            int x, y, z;
            cin >> x >> y >> z;
            root[curT + 1] = addRange(x, y, z, 1, n, root[curT]);
            ++curT;
        } else if (op == "Q") {
            int x, y;
            cin >> x >> y;
            cout << queryRange(x, y, 1, n, root[curT]) << '\n';
        } else if (op == "H") {
            int x, y, z;
            cin >> x >> y >> z;
            cout << queryRange(x, y, 1, n, root[z]) << '\n';
        } else {
            int x;
            cin >> x;
            curT = x;
        }
    }
}
