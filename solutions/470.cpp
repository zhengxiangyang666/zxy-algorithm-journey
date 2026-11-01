#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string s, l, r;
    int m;
    cin >> s;
    cin >> m;
    cin >> l >> r;
    int n = (int)s.size();

    vector<vector<int>> nxt(n + 1, vector<int>(10, n));
    for (int i = n - 1; i >= 0; --i) {
        for (int d = 0; d < 10; ++d) {
            nxt[i][d] = nxt[i + 1][d];
        }
        nxt[i][s[i] - '0'] = i;
    }

    int pos = 0;
    for (int i = 0; i < m; ++i) {
        if (pos >= n) {
            cout << "YES\n";
            return;
        }
        int L = l[i] - '0';
        int R = r[i] - '0';
        int best = -1;
        for (int d = L; d <= R; ++d) {
            int p = nxt[pos][d];
            if (p == n) {
                cout << "YES\n";
                return;
            }
            best = max(best, p);
        }
        pos = best + 1;
    }
    cout << "NO\n";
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
