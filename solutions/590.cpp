#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
i64 s[MAXN];
int a[MAXN], p[MAXN];

struct Node {
    i64 val;
    int id;
} b[MAXN];

bool cmp(const Node& x, const Node& y) {
    return x.val > y.val;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
        b[i].val = s[i - 1];
        b[i].id = i;
    }

    sort(b + 1, b + n + 1, cmp);

    for (int i = 1; i <= n; ++i) {
        p[b[i].id] = i;
    }

    for (int i = 1; i <= n; ++i) {
        cout << p[i] << (i == n ? '\n' : ' ');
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
