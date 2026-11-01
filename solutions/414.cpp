#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1005;
int a[MAXN], b[MAXN];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    bool ok = true;
    for (int i = 1; i <= n && ok; ++i) {
        if (a[i] == b[i]) continue;
        if (a[i] > b[i]) {
            ok = false;
            break;
        }
        bool found = false;
        for (int j = i - 1; j >= 1; --j) {
            if (a[j] == b[i]) {
                found = true;
                break;
            }
            if (a[j] > b[i] || b[i] > b[j]) break;
        }
        if (!found) {
            for (int j = i + 1; j <= n; ++j) {
                if (a[j] == b[i]) {
                    found = true;
                    break;
                }
                if (a[j] > b[i] || b[i] > b[j]) break;
            }
        }
        if (!found) {
            ok = false;
            break;
        }
    }

    cout << (ok ? "YES" : "NO") << '\n';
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
