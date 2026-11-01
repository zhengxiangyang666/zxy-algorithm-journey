#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

void solve() {
    int n;
    i64 m;
    cin >> n >> m;
    vector<i64> a(n + 1);
    bool flag = true;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (i > 1 && a[i - 1] % a[i] != 0) flag = false;
    }
    if (!flag) {
        cout << 0 << endl;
        return;
    }

    i64 ans = 1;
    for (int i = 2; i <= n; ++i) {
        i64 d = a[i - 1] / a[i];
        i64 x = m / a[i];
        i64 y = 0;
        vector<i64> num;
        i64 tmp = d;
        for (i64 p = 2; p * p <= tmp; ++p) {
            if (tmp % p == 0) {
                int sz = num.size();
                for (int j = 0; j < sz; ++j) num.push_back(-num[j] * p);
                num.push_back(p);
                while (tmp % p == 0) tmp /= p;
            }
        }
        if (tmp > 1) {
            int sz = num.size();
            for (int j = 0; j < sz; ++j) num.push_back(-num[j] * tmp);
            num.push_back(tmp);
        }
        for (i64 v : num) y += x / v;
        ans = ans * (x - y) % MOD;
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
