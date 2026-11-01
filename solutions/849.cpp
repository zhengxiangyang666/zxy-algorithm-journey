#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int n;
int p[MAXN], d[MAXN], rk[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 1; i <= n; ++i) cin >> d[i];

    for (int i = n; i >= 1; --i) {
        vector<int> cand;
        for (int j = i + 1; j <= n; ++j) {
            if (p[j] > p[i]) {
                cand.push_back(rk[j]);
            }
        }

        if (d[i] > (int)cand.size()) {
            cout << -1 << endl;
            return;
        }

        int r;
        if (cand.empty()) {
            r = 1;
        } else {
            sort(cand.begin(), cand.end(), greater<int>());
            if (d[i] == 0) {
                r = cand[0] + 1;
            } else {
                r = cand[d[i] - 1];
            }
        }

        rk[i] = r;

        for (int j = i + 1; j <= n; ++j) {
            if (rk[j] >= r) {
                rk[j]++;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << rk[i] << (i == n ? endl : ' ');
    }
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
