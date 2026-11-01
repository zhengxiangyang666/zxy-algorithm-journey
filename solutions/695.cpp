#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 1e9 + 7;

void solve() {
    int n;
    cin >> n;
    vector<int> pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pos[x] = i;
    }

    vector<i64> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    int L = pos[0], R = pos[0];
    int fixedCnt = 1;
    for (int x = 1; x < n; ++x) {
        int p = pos[x];
        if (p < L || p > R) {
            ++fixedCnt;
            L = min(L, p);
            R = max(R, p);
        }
    }

    int freeCnt = n - fixedCnt;
    cout << fact[freeCnt] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
