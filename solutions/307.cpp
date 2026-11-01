#include <bits/stdc++.h>
using namespace std;

int n, a[200100], b[200100], pos[200100];
vector<pair<int,int>> ops;

void swp(int x, int y) {
    if (x == y) return;
    ops.push_back({x, y});
    swap(a[x], a[y]);
    swap(pos[a[x]], pos[a[y]]);
    swap(b[x], b[y]);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i], pos[a[i]] = i;
    for (int i = 1; i <= n; ++i) cin >> b[i];
    ops.clear();
    
    int mid = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] == b[i]) {
            if (n % 2 == 0 || mid) { cout << "-1\n"; return; }
            mid = i;
        } else {
            int j = pos[b[i]];
            if (b[j] != a[i]) { cout << "-1\n"; return; }
        }
    }
    
    if (n & 1) swp(mid, (n + 1) / 2);
    for (int i = 1; i <= n / 2; ++i) {
        swp(pos[b[i]], n - i + 1);
    }
    
    cout << ops.size() << '\n';
    for (auto [x, y] : ops) cout << x << ' ' << y << '\n';
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T; cin >> T; while (T--) solve();
}
