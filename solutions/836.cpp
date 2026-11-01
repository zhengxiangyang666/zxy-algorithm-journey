#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int count(int start, int step, int n) {
    if (start > n) return 0;
    return (n - start) / step + 1;
}

void solve() {
    int n;
    cin >> n;

    vector<bool> good(n, true);
    int low = 0;

    for (int bit = 0; (1 << bit) <= n; ++bit) {
        int m = 1 << bit;
        int st = 2 * m;

        int t0, t1;
        if (low != 0) {
            t0 = count(low, st, n);
            t1 = count(low + m, st, n);
        } else {
            t0 = count(0, st, n) - 1;
            t1 = count(m, st, n);
        }

        int cnt0 = 0, cnt1 = 0;
        vector<int> res(n, -1);
        for (int i = 0; i < n - 1; ++i) {
            if (!good[i]) continue;
            cout << "? " << (i + 1) << " " << m << endl;
            int r;
            cin >> r;
            res[i] = r;
            if (r) cnt1++;
            else cnt0++;
        }

        if (cnt0 < t0) {
            for (int i = 0; i < n - 1; ++i) {
                if (good[i] && res[i] == 1) good[i] = false;
            }
        } else {
            for (int i = 0; i < n - 1; ++i) {
                if (good[i] && res[i] == 0) good[i] = false;
            }
            low += m;
        }
    }

    cout << "! " << low << endl;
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
