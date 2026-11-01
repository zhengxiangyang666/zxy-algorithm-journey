#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a;
    for (int i = 0; i < n; ++i) {
        i64 x;
        cin >> x;
        if (x > 0) a.push_back(x);
    }

    if (a.empty()) {
        cout << "Bob\n";
        return;
    }

    sort(a.begin(), a.end());

    int m = a.size();
    vector<i64> d(m);
    d[0] = a[0];
    for (int i = 1; i < m; ++i) {
        d[i] = a[i] - a[i - 1];
    }

    int cnt = 0;
    for (int i = 0; i < m; ++i) {
        if (d[i] == 1) {
            ++cnt;
        } else {
            cout << (cnt % 2 == 0 ? "Alice" : "Bob") << '\n';
            return;
        }
    }

    cout << (m % 2 == 1 ? "Alice" : "Bob") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
