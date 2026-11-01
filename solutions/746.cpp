#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

void solve() {
    string s;
    cin >> s;
    vector<int> v;
    int k = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (s[i] == ')') {
            if (s[i - 1] == '(') ++k;
            else v.push_back(k);
        }
    }
    i64 ans = 1;
    int j = 0;
    for (int i = (int)v.size() - 1; i >= 0; --i) {
        int d = v[i];
        ans = ans * (k - d + 1 + j) % MOD;
        ++j;
    }
    cout << ans << endl;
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
