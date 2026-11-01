#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int n, q, a[MAXN];
int sum[MAXN << 2];
set<int> pos;

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void build(int l, int r, int i) {
    if (l == r) {
        sum[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void add(int p, int delta, int l, int r, int i) {
    if (l == r) {
        sum[i] += delta;
        return;
    }
    int mid = (l + r) >> 1;
    if (p <= mid) add(p, delta, l, mid, i << 1);
    else add(p, delta, mid + 1, r, i << 1 | 1);
    up(i);
}

int query(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    int ans = 0;
    if (ql <= mid) ans += query(ql, qr, l, mid, i << 1);
    if (qr > mid) ans += query(ql, qr, mid + 1, r, i << 1 | 1);
    return ans;
}

bool check(int x) {
    int sum1 = query(1, n, 1, n, 1);
    if (x <= sum1 && (x & 1) == (sum1 & 1)) return true;
    if (pos.empty()) return false;

    int first_one = *pos.begin();
    int last_one = *pos.rbegin();

    int sum2 = 0;
    if (first_one + 1 <= n) sum2 = max(sum2, query(first_one + 1, n, 1, n, 1));
    if (last_one - 1 >= 1) sum2 = max(sum2, query(1, last_one - 1, 1, n, 1));

    return x <= sum2 && (x & 1) == (sum2 & 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> q;
        pos.clear();
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            if (a[i] == 1) pos.insert(i);
        }
        build(1, n, 1);

        while (q--) {
            int op, x, k;
            cin >> op >> x;
            if (op == 1) {
                cout << (check(x) ? "YES" : "NO") << '\n';
            } else {
                cin >> k;
                if (a[x] == 1) pos.erase(x);
                int delta = k - a[x];
                a[x] = k;
                add(x, delta, 1, n, 1);
                if (a[x] == 1) pos.insert(x);
            }
        }
    }
    return 0;
}
