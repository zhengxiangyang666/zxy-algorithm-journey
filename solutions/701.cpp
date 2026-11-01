#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, k;
int a[MAXN], b[MAXN], cnt[MAXN];
int father[MAXN], sz[MAXN];
int d[MAXN]; 

void build() {
    for (int i = 0; i <= n; ++i) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx != fy) {
        if (sz[fx] >= sz[fy]) {
            sz[fx] += sz[fy];
            father[fy] = fx;
        }
        else {
            sz[fy] += sz[fx];
            father[fx] = fy;
        }
    }
}

void clear_data() {
    for (int i = 1; i <= n; ++i) {
        cnt[i] = d[i] = 0;
    }
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    build();
    clear_data();

    bool flag = true;
    for (int i = 1; i <= n - k; ++i) {
        if (a[i] != a[i + k]) {
            if (b[i] != -1 && b[i] != a[i]) { flag = false; break; }
            if (b[i + k] != -1 && b[i + k] != a[i + k]) { flag = false; break; }
            b[i] = a[i];
            b[i + k] = a[i + k];
        }
    }
    if (!flag) {
        cout << "NO\n";
        clear_data();
        return;
    }

    for (int i = 1; i <= n - k; ++i) {
        if (a[i] == a[i + k]) {
            unionSet(i, i + k);
        }
    }

    flag = true;
    for (int i = 1; i <= n; ++i) {
        if (b[i] != -1) {
            int root = find(i);
            if (d[root] && d[root] != b[i]) { flag = false; break; }
            if (!d[root]) d[root] = b[i];
        }
    }
    if (!flag) {
        cout << "NO\n";
        clear_data();
        return;
    }

    for (int i = 1; i <= n; ++i) cnt[i] = 0;
    for (int i = 1; i <= k; ++i) cnt[a[i]]++;
    flag = true;
    for (int i = 1; i <= k; ++i) {
        if (b[i] != -1) {
            cnt[b[i]]--;
            if (cnt[b[i]] < 0) { flag = false; break; }
        }
    }
    for (int i = k + 1; i <= n && flag; ++i) {
        cnt[a[i - k]]--;
        cnt[a[i]]++;
        if (b[i - k] != -1) cnt[b[i - k]]++;
        if (b[i] != -1) {
            cnt[b[i]]--;
            if (cnt[b[i]] < 0) { flag = false; break; }
        }
        if (cnt[a[i - k]] < 0) { flag = false; break; }
    }
    if (!flag) {
        cout << "NO\n";
        clear_data();
        return;
    }

    cout << "YES\n";
    clear_data();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
