#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    int a, b;
};

bool cmp(const Node& x, const Node& y) {
    return x.a + x.b - 1 > y.a + y.b - 1;
}

void solve() {
    int n;
    cin >> n;
    vector<Node> c(n);
    for (int i = 0; i < n; ++i) cin >> c[i].a;
    for (int i = 0; i < n; ++i) cin >> c[i].b;

    sort(c.begin(), c.end(), cmp);

    i64 ans = 0;
    int op = 0;
    for (int i = 0; i < n; ++i) {
        if (op == 0) ans += c[i].a - 1;
        else ans -= c[i].b - 1;
        op ^= 1;
    }

    cout << ans << '\n';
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
