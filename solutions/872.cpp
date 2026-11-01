#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

void solve() {
    int n, q;
    cin >> n >> q;

    int N = 1 << n;
    vector<int> cap(2 * N, N);
    vector<int> L(N + 1, 0), R(N + 1, N - 1);
    vector<char> constrained(N + 1, 0);

    for (int i = 0; i < q; ++i) {
        int u, x;
        cin >> u >> x;

        cap[u] = min(cap[u], x);

        int d = 31 - __builtin_clz((unsigned)u);
        int length = N >> d;
        int left = (u - (1 << d)) * length;
        int right = left + length - 1;

        constrained[x] = 1;
        L[x] = max(L[x], left);
        R[x] = min(R[x], right);
    }

    for (int u = 2; u < 2 * N; ++u) {
        cap[u] = min(cap[u], cap[u >> 1]);
    }

    vector<int> cnt(N + 1, 0), ways(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        int x = cap[N + i];
        ++cnt[x];
        if (L[x] <= i && i <= R[x]) {
            ++ways[x];
        }
    }

    i64 ans = 1;
    int available = 0;

    for (int x = N; x >= 1; --x) {
        available += cnt[x];

        int choices;
        if (constrained[x]) {
            choices = ways[x];
        } else {
            choices = available - (N - x);
        }

        if (choices <= 0) {
            cout << 0 << endl;
            return;
        }

        ans = ans * choices % MOD;
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
