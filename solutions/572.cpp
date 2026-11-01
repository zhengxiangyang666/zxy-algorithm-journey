#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 26;
int father[MAXN];
int sz[MAXN];

void build() {
    for (int i = 0; i < MAXN; ++i) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

bool isSameSet(int x, int y) {
    return find(x) == find(y);
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] >= sz[fy]) {
        sz[fx] += sz[fy];
        father[fy] = fx;
    } else {
        sz[fy] += sz[fx];
        father[fx] = fy;
    }
}

void solve() {
    int n;
    string A, B;
    cin >> n >> A >> B;

    build();
    int ans = 0;
    bool ok = true;

    for (int i = 0; i < n; ++i) {
        int a = A[i] - 'a';
        int b = B[i] - 'a';
        if (a > b) { ok = false; break; }
        if (a == b) continue;
        if (!isSameSet(a, b)) {
            unionSet(a, b);
            ++ans;
        }
    }

    if (!ok) cout << -1 << endl;
    else cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
