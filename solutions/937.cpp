#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 5010;

int n, w[N];
i64 v[N];

bool check(int d) {
    v[1] = d;
    v[n] = d + 1;
    for (int i = n - 1; i >= 2; --i) {
        v[i] = v[1] + v[i + 1] + 1;
    }
    for (int i = 1; i < n; ++i) {
        if (v[i] * w[i + 1] <= v[i + 1] * w[i]) return false;
    }
    return true;
}

void solve() {
    cin >> n;

    w[1] = 1;
    for (int i = 2; i <= n; ++i) {
        w[i] = n - i + 2;
    }

    int l = 2, r = n;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }

    check(l);

    cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        cout << w[i] << (i == n ? '\n' : ' ');
    }
    for (int i = 1; i <= n; ++i) {
        cout << v[i] << (i == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
