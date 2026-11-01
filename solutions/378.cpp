#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    i64 total = 0;
    for (int i = 1; i <= n; ++i) total += a[i];

    vector<i64> pre(n + 2, 0), suf(n + 2, 0);
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + abs(a[i]);
    for (int i = n; i >= 1; --i) suf[i] = suf[i + 1] + a[i];

    i64 ans = total;
    int pos = 0;

    for (int i = 1; i <= n; ++i) {
        if (a[i] > 0) {
            i64 cur = pre[i - 1] + suf[i + 1] - a[i];
            if (cur > ans) {
                ans = cur;
                pos = i;
            }
        }
    }

    if (pos == 0) {
        cout << "0\n\n";
        return;
    }

    vector<int> vec;
    vec.push_back(pos);
    int now = 1;

    for (int i = pos - 1; i >= 1; --i) {
        if (now * a[i] > 0) {
            vec.push_back(i);
            now = -now;
        }
    }

    cout << vec.size() << '\n';
    for (int i = 0; i < (int)vec.size(); ++i) {
        cout << vec[i] << (i + 1 == vec.size() ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
