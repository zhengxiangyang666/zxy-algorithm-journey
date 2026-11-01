#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

struct node {
    int x, id;
} a[N];

int rk[N];

bool cmp(node a, node b) {
    return a.x == b.x ? a.id > b.id : a.x < b.x;
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].x;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);

    for (int i = 1; i <= n; ++i) rk[i] = i - 1;
    int tmp = m, cnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (tmp < a[i].x) rk[a[i].id]++;
        else tmp -= a[i].x, cnt++;
    }

    int ans2 = 0, x = 0;
    for (int i = 1; i <= n; ++i) {
        if (rk[i] > cnt) ans2++;
        rk[i] = i - 1;
        if (a[i].id - 1 == cnt) x = i;
    }
    int ans = ans2 + 1;

    cnt = 0;
    tmp = m;
    if (tmp >= a[x].x) {
        tmp -= a[x].x;
        a[x].x = tmp + 1000000;
        rk[a[x].id]--;
        cnt++;
    }
    for (int i = 1; i <= n; ++i) {
        if (tmp < a[i].x) rk[a[i].id]++;
        else tmp -= a[i].x, cnt++;
    }

    ans2 = 0;
    for (int i = 1; i <= n; ++i)
        if (rk[i] > cnt) ans2++;
    
    cout << min(ans, ans2 + 1) << endl;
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
