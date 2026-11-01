#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 205;
int n, m;
string s[MAXN];
int a[MAXN][MAXN];
bool check(char target) {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            a[i][j] = (s[i][j] == target);
        }
    }
    vector<string> res;
    for (int op = 1; op <= 401; ++op) {
        bool any = false;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                if (a[i][j]) {
                    any = true;
                    break;
                }
            }
            if (any) break;
        }
        if (!any) break;
        if (op == 401) return false;

        string now;
        int pos = 1;
        for (int i = 1; i <= n; ++i) {
            int step = pos;
            a[i][pos] ^= 1;
            for (int j = m; j > pos; --j) {
                if (a[i][j]) {
                    step = j;
                    break;
                }
            }
            while (pos < step) {
                ++pos;
                a[i][pos] ^= 1;
                now += 'R';
            }
            if (i != n) now += 'D';
        }
        while (pos + 1 <= m) {
            ++pos;
            a[n][pos] ^= 1;
            now += 'R';
        }
        res.push_back(now);
    }

    cout << "YES" << endl;
    cout << res.size() << endl;
    for (auto &v : res) {
        cout << v << endl;
    }
    return true;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> s[i];
        s[i] = " " + s[i];
    }
    if (check('W')) return;
    if (check('B')) return;
    cout << "NO" << endl;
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
