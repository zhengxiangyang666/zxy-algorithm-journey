#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> t(n);
    for (int i = 0; i < n; ++i) cin >> t[i];

    bool allSame = true;
    for (int i = 1; i < n; ++i) {
        if (t[i] != t[0]) {
            allSame = false;
            break;
        }
    }
    if (allSame) {
        cout << "1" << endl;
        for (int i = 0; i < n; ++i) cout << "1 ";
        cout << endl;
        return;
    }

    int samePos = -1;
    for (int i = 0; i < n; ++i) {
        if (t[i] == t[(i + 1) % n]) {
            samePos = i;
            break;
        }
    }

    if (n % 2 == 0 || samePos != -1) {
        cout << "2" << endl;
        vector<int> color(n);
        if (n % 2 == 0) {
            for (int i = 0; i < n; ++i) color[i] = (i % 2) + 1;
        } else {
            int start = (samePos + 1) % n;
            for (int i = 0; i < n; ++i) {
                color[(start + i) % n] = (i % 2) + 1;
            }
        }
        for (int i = 0; i < n; ++i) cout << color[i] << ' ';
        cout << endl;
        return;
    }

    cout << "3" << endl;
    for (int i = 0; i < n - 1; ++i) cout << (i % 2) + 1 << ' ';
    cout << "3" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
