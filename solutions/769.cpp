#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXC = 1000005;

int n, C;
i64 val[MAXC];
i64 best[MAXC];

void solve() {
    cin >> n >> C;
    for (int i = 0; i < n; ++i) {
        int c, d, h;
        cin >> c >> d >> h;
        val[c] = max(val[c], 1LL * d * h);
    }

    for (int c = 1; c <= C; ++c) {
        if (val[c] == 0) continue;
        for (int k = 1, cost = c; cost <= C; ++k, cost += c) {
            best[cost] = max(best[cost], k * val[c]);
        }
    }

    for (int i = 1; i <= C; ++i) {
        best[i] = max(best[i], best[i - 1]);
    }

    int m;
    cin >> m;
    while (m--) {
        int D, H;
        cin >> D >> H;
        i64 need = 1LL * D * H;
        if (best[C] <= need) {
            cout << -1 << endl;
        } else {
            cout << (int)(upper_bound(best + 1, best + C + 1, need) - best) << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
