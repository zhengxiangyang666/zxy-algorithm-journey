#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void get_even_divisors(i64 val, vector<i64>& divs) {
    for (i64 i = 1; i * i <= val; ++i) {
        if (val % i == 0) {
            i64 d1 = i, d2 = val / i;
            if (d1 % 2 == 0 && d1 >= 2) divs.push_back(d1);
            if (d2 != d1 && d2 % 2 == 0 && d2 >= 2) divs.push_back(d2);
        }
    }
}

void solve() {
    i64 n, x;
    cin >> n >> x;

    if (n == x) {
        cout << -1 << '\n';
        return;
    }

    set<i64> ans;

    i64 d = n - x;
    if (d > 0 && d % 2 == 0) {
        vector<i64> divs;
        get_even_divisors(d, divs);
        for (i64 t : divs) {
            i64 k = t / 2 + 1;
            if (k >= x && k > 1) ans.insert(k);
        }
    }

    i64 e = n + x - 2;
    if (e > 0 && e % 2 == 0) {
        vector<i64> divs;
        get_even_divisors(e, divs);
        for (i64 t : divs) {
            i64 k = t / 2 + 1;
            if (x >= 2 && x <= k - 1 && k > 1) ans.insert(k);
        }
    }

    cout << ans.size() << '\n';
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
