#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1005;
const int MAXM = 505;
const double EPS = 1e-8;

struct Node {
    double val[MAXM];
    int w;
} a[MAXN];

int basis[MAXM];

bool cmp(const Node& x, const Node& y) {
    return x.w < y.w;
}

bool insert(int idx, int m) {
    for (int i = 0; i < m; ++i) {
        if (fabs(a[idx].val[i]) < EPS) continue;
        if (basis[i] == -1) {
            basis[i] = idx;
            return true;
        }
        double rate = a[idx].val[i] / a[basis[i]].val[i];
        for (int j = i; j < m; ++j) {
            a[idx].val[j] -= rate * a[basis[i]].val[j];
        }
    }
    return false;
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) cin >> a[i].val[j];
    }
    for (int i = 0; i < n; ++i) cin >> a[i].w;

    sort(a, a + n, cmp);

    for (int i = 0; i < m; ++i) basis[i] = -1;

    int cnt = 0;
    i64 cost = 0;
    for (int i = 0; i < n; ++i) {
        if (insert(i, m)) {
            ++cnt;
            cost += a[i].w;
        }
    }

    cout << cnt << ' ' << cost << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
