#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    map<int, int> mp;
    for (int i = 0; i < m; ++i) {
        int r, c;
        cin >> r >> c;
        mp[c] += r;
    }
    mp[n + 1] = 3;

    int status = 0;
    int last = 0;

    for (auto &p : mp) {
        int col = p.first;
        int mask = p.second;

        if (mask == 3) {
            if (status != 0) {
                cout << "NO" << endl;
                return;
            }
            continue;
        }

        int now = (mask == 1 ? 2 : 1);

        if (status == 0) {
            status = now;
            last = col;
        } else {
            int gap = col - last - 1;
            if ((gap & 1) == (status == now)) {
                cout << "NO" << endl;
                return;
            }
            status = 0;
        }
    }

    cout << "YES" << endl;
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
