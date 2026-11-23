#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 400005;
int n;
int tr[N];
i64 f[N][2];

void add(int p, int v) {
    for (; p <= n; p += p & -p) tr[p] += v;
}

i64 sum(int p) {
    i64 s = 0;
    for (; p > 0; p -= p & -p) s += tr[p];
    return s;
}

i64 ask(int l, int r) {
    if (l > r) swap(l, r);
    return sum(r) - sum(l - 1);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) tr[i] = 0;
    map<int, vector<int>, greater<int>> mp;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        mp[x].push_back(i);
    }
    for (int i = 1; i <= n; i++) add(i, 1);
    int pl = 1, pr = 1, c = 0;
    f[0][0] = f[0][1] = 0;
    for (auto &it : mp) {
        c++;
        int l = it.second[0], r = it.second.back();
        for (int id : it.second) add(id, -1);
        f[c][0] = min(f[c - 1][0] + ask(r, pl), f[c - 1][1] + ask(r, pr));
        f[c][1] = min(f[c - 1][0] + ask(l, pl), f[c - 1][1] + ask(l, pr));
        i64 k = ask(l, r);
        f[c][0] += k;
        f[c][1] += k;
        pl = l;
        pr = r;
    }
    cout << min(f[c][0], f[c][1]) + n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 400005;
int n, m;
int a[N], b[N], rk[N];
int hd[N], nx[N];
int tr[N], L[N], R[N];
i64 f[N][2];
void add(int p, int v) {
    for (; p <= n; p += p & -p) tr[p] += v;
}
i64 sum(int p) {
    i64 s = 0;
    for (; p > 0; p -= p & -p) s += tr[p];
    return s;
}
i64 ask(int l, int r) {
    if (l > r) swap(l, r);
    return sum(r) - sum(l - 1);
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        tr[i] = 0;
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1, greater<int>());
    m = 0;
    for (int i = 1; i <= n; i++) {
        rk[i] = lower_bound(b + 1, b + n + 1, a[i], greater<int>()) - b;
        m = max(m, rk[i]);
    }
    for (int i = 0; i <= m; i++) L[i] = R[i] = hd[i] = 0;
    for (int i = 1; i <= n; i++) {
        if (!L[rk[i]]) L[rk[i]] = i;
        R[rk[i]] = i;
        nx[i] = hd[rk[i]];
        hd[rk[i]] = i;
    }
    for (int i = 1; i <= n; i++) add(i, 1);
    L[0] = R[0] = 1;
    f[0][0] = f[0][1] = 0;
    for (int i = 1; i <= m; i++) {
        for (int p = hd[i]; p; p = nx[p]) add(p, -1);
        f[i][0] = min(f[i - 1][0] + ask(R[i], L[i - 1]), f[i - 1][1] + ask(R[i], R[i - 1]));
        f[i][1] = min(f[i - 1][0] + ask(L[i], L[i - 1]), f[i - 1][1] + ask(L[i], R[i - 1]));
        i64 k = ask(L[i], R[i]);
        f[i][0] += k;
        f[i][1] += k;
    }
    cout << min(f[m][0], f[m][1]) + n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
