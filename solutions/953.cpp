#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2e5 + 5;
const int MOD = 998244353;

i64 arr[MAXN];
i64 sum1[MAXN << 2], sum2[MAXN << 2], sm[MAXN << 2];
i64 add[MAXN << 2];
int n, q;
i64 inv7;

i64 qpow(i64 a, i64 b) {
    i64 ans = 1;
    while (b) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return ans;
}

void lazy(int i, i64 v, int n) {
    sum1[i] = sum1[i] * qpow(7, v) % MOD;
    sum2[i] = sum2[i] * qpow(inv7, v) % MOD;
    sm[i] += v * n;
    add[i] += v;
}

void up(int i) {
    sum1[i] = (sum1[i << 1] + sum1[i << 1 | 1]) % MOD;
    sum2[i] = (sum2[i << 1] + sum2[i << 1 | 1]) % MOD;
    sm[i] = sm[i << 1] + sm[i << 1 | 1];
}

void down(int i, int ln, int rn) {
    if (add[i] != 0) {
        lazy(i << 1, add[i], ln);
        lazy(i << 1 | 1, add[i], rn);
        add[i] = 0;
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        sum1[i] = qpow(7, arr[l]);
        sum2[i] = qpow(inv7, arr[l]);
        sm[i] = arr[l];
    } else {
        int mid = (l + r) >> 1;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
    add[i] = 0;
}

void addRange(int jobl, int jobr, i64 jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv, r - l + 1);
    } else {
        int mid = (l + r) >> 1;
        down(i, mid - l + 1, r - mid);
        if (jobl <= mid) {
            addRange(jobl, jobr, jobv, l, mid, i << 1);
        }
        if (jobr > mid) {
            addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}

i64 querySm(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return sm[i];
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    i64 ans = 0;
    if (jobl <= mid) ans += querySm(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += querySm(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans;
}

i64 querySum1(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return sum1[i];
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    i64 ans = 0;
    if (jobl <= mid) ans += querySum1(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += querySum1(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans % MOD;
}

i64 querySum2(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return sum2[i];
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    i64 ans = 0;
    if (jobl <= mid) ans += querySum2(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += querySum2(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans % MOD;
}

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    build(1, n, 1);
    while (q--) {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1) {
            i64 v;
            cin >> v;
            addRange(l, r, v, 1, n, 1);
        } else {
            i64 s = querySm(l, r, 1, n, 1);
            int len = r - l + 1;
            if (s % (len / 2) != 0) {
                cout << "NO\n";
                continue;
            }
            i64 S = s / (len / 2);
            i64 ans1 = querySum1(l, r, 1, n, 1);
            i64 ans2 = querySum2(l, r, 1, n, 1);
            i64 base = qpow(7, S);
            if (ans1 == ans2 * base % MOD) {
                cout << "YES\n";
            } else {
                cout << "NO\n";
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    inv7 = qpow(7, MOD - 2);
    solve();
    return 0;
}
