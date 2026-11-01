#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 1e5 + 5;
int n;
i64 m;
struct Node {
    i64 w, l, r;
    bool operator<(Node other) const { return other.w < w; }
}a[N];
void solve() {
    cin >> n >> m;
    i64 sum = 0, base = 0;
    vector<i64> p1(n + 1), p2(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i].w >> a[i].l >> a[i].r;
        sum += a[i].l;
        base += a[i].w * a[i].l;
        a[i].r = a[i].r - a[i].l;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        p1[i] = a[i].r + p1[i - 1];
        p2[i] = p2[i - 1] + a[i].r * a[i].w;
    }
    i64 ans = 0;
    i64 diff = m - sum;
    for (int i = 1; i <= n; i++) {
        i64 cur = diff + a[i].l;
        int pos = min<int>(lower_bound(p1.begin() + 1, p1.begin() + n + 1, cur) - p1.begin(), i);
        i64 rem = base - a[i].l * a[i].w;
        ans = max(ans, rem + p2[pos - 1] + (cur - p1[pos - 1]) * a[pos].w);
    }
    cout << ans << endl;
}
int main() {
    cin.tie(0)->sync_with_stdio(0);
    solve();
    return 0;
}
