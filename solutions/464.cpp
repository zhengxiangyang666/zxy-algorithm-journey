#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int father[MAXN];
i64 dist[MAXN];

int find(int i) {
    if (i != father[i]) {
        int tmp = father[i];
        father[i] = find(tmp);
        dist[i] += dist[tmp];
    }
    return father[i];
}

void unionSet(int l, int r, i64 v) {
    int lf = find(l), rf = find(r);
    if (lf != rf) {
        father[lf] = rf;
        dist[lf] = v + dist[r] - dist[l];
    }
}

void prepare(int n) {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        dist[i] = 0;
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    prepare(n);
    bool ok = true;
    for (int i = 0; i < m; i++) {
        int a, b;
        i64 d;
        cin >> a >> b >> d;
        if (!ok) continue;
        int ra = find(a), rb = find(b);
        if (ra != rb) {
            unionSet(a, b, d);
        } else {
            if (dist[a] - dist[b] != d) {
                ok = false;
            }
        }
    }
    cout << (ok ? "YES" : "NO") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
