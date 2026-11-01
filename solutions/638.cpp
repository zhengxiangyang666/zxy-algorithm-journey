#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Seg {
    int l, r, id;
};
bool cmpL(const Seg& a, const Seg& b) {
    if (a.l != b.l) return a.l < b.l;
    return a.r < b.r;
}
bool cmpR(const Seg& a, const Seg& b) {
    return a.r > b.r;
}
void solve() {
    int n, f;
    cin >> n >> f;

    vector<Seg> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].l >> a[i].r;
        a[i].id = i;
    }

    vector<int> vis(n, 0);
    vector<int> path;
    i64 ans = 0;

    sort(a.begin(), a.end(), cmpL);

    for (int i = 0; i < n; ++i) {
        if (vis[a[i].id]) continue;
        if (a[i].l <= f && a[i].r >= f) {
            ans += a[i].r - a[i].l;
            f = a[i].r;
            vis[a[i].id] = 1;
            path.push_back(a[i].id);
        }
        else if (a[i].l >= f) {
            ans += a[i].l - f;
            f = a[i].r;
            ans += a[i].r - a[i].l;
            vis[a[i].id] = 1;
            path.push_back(a[i].id);
        }
    }

    sort(a.begin(), a.end(), cmpR);

    for (int i = 0; i < n; ++i) {
        if (vis[a[i].id]) continue;
        ans += a[i].r - a[i].l;
        vis[a[i].id] = 1;
        path.push_back(a[i].id);
    }

    cout << ans << '\n';
    for (int i = 0; i < (int)path.size(); ++i) {
        cout << path[i] + 1 << (i + 1 == (int)path.size() ? '\n' : ' ');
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
