#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 0x3f3f3f3f;

void solve() {
    string s;
    cin >> s;
    int n = (int)s.size();
    s = " " + s;

    int k;
    cin >> k;
    vector<string> t(k + 1);
    for (int i = 1; i <= k; ++i) cin >> t[i];
    vector<int> f(n + 1, INF), pre(n + 1, 0);
    vector<pair<int, int>> a(n + 1);
    f[0] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= k; ++j) {
            int len = (int)t[j].size();
            if (i >= len && s.substr(i - len + 1, len) == t[j]) {
                for (int l = i - len; l < i; ++l) {
                    if (f[l] + 1 < f[i]) {
                        f[i] = f[l] + 1;
                        pre[i] = l;
                        a[i] = { i - len + 1, j };
                    }
                }
            }
        }
    }

    if (f[n] == INF) {
        cout << -1 << endl;
    }
    else {
        cout << f[n] << endl;
        int now = n;
        while (now) {
            cout << a[now].second << ' ' << a[now].first << endl;
            now = pre[now];
        }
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
