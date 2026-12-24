#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1000005;

int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt;
int A[MAXN], B[MAXN], n, T;
string s;

void add(int u, int v) {
    to[++ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
    to[++ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt;
}

void solve() {
    cin >> n >> s;
    s = " " + s;
    ecnt = 0;
    for (int i = 1; i <= n; i++) head[i] = A[i] = B[i] = 0;
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        add(u, v);
    }
    for (int u = 1; u <= n; u++)
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (s[v] == 'S') A[u]++;
            if (s[v] == 'C') B[u]++;
        }
    i64 ans = 0;
    for (int x = 1; x <= n; x++) {
        if (s[x] != 'C') continue;
        i64 sa = 0, sb = 0;
        for (int e = head[x]; e; e = nxt[e]) {
            int w = to[e];
            if (s[w] == 'C') sa += A[w];
            else if (s[w] == 'P') sb += B[w] - 1;
        }
        ans += sa * sb;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> T;
    while (T--) solve();
    return 0;
}
