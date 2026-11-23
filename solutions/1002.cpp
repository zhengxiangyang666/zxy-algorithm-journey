#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int n, m, k;
i64 full;
vector<i64> p[10];
int sz[10];
int sm[1 << 9];
map<pair<i64, int>, i64> dp;

int pc(i64 x) {
    int s = 0;
    for (int i = 0; i < 64; i++) s += x >> i & 1;
    return s;
}

int ctz(i64 x) {
    int c = 0;
    while (!(x & 1)) {
        x >>= 1;
        ++c;
    }
    return c;
}

i64 dfs(i64 map, int mask) {
    if (map == full) return 1;
    if (pc(full & ~map) > sm[(1 << k) - 1] - sm[mask]) return 0;
    auto it = dp.find({map, mask});
    if (it != dp.end()) return (*it).second;
    i64 rem = full & ~map;
    int c = ctz(rem);
    i64 ans = 0;
    for (int i = 0; i < k; i++) {
        if (mask >> i & 1) continue;
        for (i64 q : p[i]) {
            if (!(q >> c & 1)) continue;
            if (q & map) continue;
            ans += dfs(map | q, mask | 1 << i);
        }
    }
    return dp[{map, mask}] = ans;
}

void solve() {
    cin >> n >> m >> k;
    full = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char s;
            cin >> s;
            if (s == '.') full |= 1ull << (i * m + j);
        }
    }
    for (int i = 0; i < k; i++) {
        int r, c;
        cin >> r >> c;
        char a[10][10];
        sz[i] = 0;
        for (int j = 0; j < r; j++)
            for (int t = 0; t < c; t++) {
                cin >> a[j][t];
                if (a[j][t] == '#') ++sz[i];
            }
        p[i].clear();
        for (int x = 0; x + r <= n; x++)
            for (int y = 0; y + c <= m; y++) {
                i64 q = 0;
                bool ok = true;
                for (int j = 0; j < r; j++)
                    for (int t = 0; t < c; t++)
                        if (a[j][t] == '#') {
                            i64 b = 1ull << ((x + j) * m + y + t);
                            if (!(full & b)) ok = false;
                            q |= b;
                        }
                if (ok) p[i].push_back(q);
            }
    }
    for (int mask = 0; mask < (1 << k); mask++) {
        int s = 0;
        for (int t = 0; t < k; t++)
            if (mask >> t & 1) s += sz[t];
        sm[mask] = s;
    }
    dp.clear();
    cout << dfs(0, 0) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n, m, k;
i64 full;
vector<i64> p[10];
map<pair<i64, int>, i64> dp;

int ctz(i64 x) {
    int c = 0;
    while (!(x & 1)) { x >>= 1; ++c; }
    return c;
}

i64 dfs(i64 map, int mask) {
    if (map == full) return 1;
    auto it = dp.find({map, mask});
    if (it != dp.end()) return (*it).second;
    i64 rem = full & ~map;
    int c = ctz(rem);
    i64 ans = 0;
    for (int i = 0; i < k; i++) {
        if (mask >> i & 1) continue;
        for (i64 q : p[i]) {
            if (!(q >> c & 1)) continue;
            if (q & map) continue;
            ans += dfs(map | q, mask | 1 << i);
        }
    }
    return dp[{map, mask}] = ans;
}

void solve() {
    cin >> n >> m >> k;
    full = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            char s;
            cin >> s;
            if (s == '.') full |= 1ull << (i * m + j);
        }
    for (int i = 0; i < k; i++) {
        int r, c;
        cin >> r >> c;
        char a[10][10];
        for (int j = 0; j < r; j++)
            for (int t = 0; t < c; t++) cin >> a[j][t];
        p[i].clear();
        for (int x = 0; x + r <= n; x++)
            for (int y = 0; y + c <= m; y++) {
                i64 q = 0;
                bool ok = true;
                for (int j = 0; j < r; j++)
                    for (int t = 0; t < c; t++)
                        if (a[j][t] == '#') {
                            i64 b = 1ull << ((x + j) * m + y + t);
                            if (!(full & b)) ok = false;
                            q |= b;
                        }
                if (ok) p[i].push_back(q);
            }
    }
    dp.clear();
    cout << dfs(0, 0) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
