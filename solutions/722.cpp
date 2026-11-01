#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    map<int, int> mp;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        int now = 1;
        int x = a[i];
        for (int j = 2; j * j <= x; ++j) {
            if (x % j == 0) {
                int cnt = 0;
                while (x % j == 0) {
                    x /= j;
                    ++cnt;
                }
                if (cnt & 1) now *= j;
            }
        }
        if (x > 1) now *= x;
        ++mp[now];
    }

    int one = 0;
    for (auto &p : mp) {
        one = max(one, p.second);
    }

    int cnt1 = 0, sum_even = 0, mx = 0;
    for (auto &p : mp) {
        if (p.first == 1) cnt1 = p.second;
        else {
            if (p.second % 2 == 0) sum_even += p.second;
            else mx = max(mx, p.second);
        }
    }
    int more = max(cnt1 + sum_even, mx);

    int q;
    cin >> q;
    while (q--) {
        i64 w;
        cin >> w;
        if (w == 0) cout << one << endl;
        else cout << more << endl;
    }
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
