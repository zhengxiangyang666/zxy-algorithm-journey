#include <bits/stdc++.h>
using namespace std;
typedef long long i64;
const int N = 200005;
int n;
i64 a[N], d[N];

bool bd(int l, int r, i64 X) {
    if (l > 1 && llabs(a[l - 1] - 2 * a[r]) > X) return false;
    if (r < n && llabs(2 * a[l] - a[r + 1]) > X) return false;
    return true;
}

bool ck(i64 X) {
    int b[2], c = 0;
    for (int i = 2; i <= n; i++)
        if (d[i] > X) { if (c == 2) return false; b[c++] = i; }
    if (c == 0) return true;
    if (c == 2) {
        for (int k = b[0] + 1; k < b[1]; k++) if (2 * d[k] > X) return false;
        return bd(b[0], b[1] - 1, X);
    }
    for (int r = b[0]; r <= n && (r == b[0] || 2 * d[r] <= X); r++)
        if (bd(b[0], r, X)) return true;
    for (int l = b[0] - 1; l >= 1 && (l == b[0] - 1 || 2 * d[l + 1] <= X); l--)
        if (bd(l, b[0] - 1, X)) return true;
    return false;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 2; i <= n; i++) d[i] = llabs(a[i] - a[i - 1]);
    i64 l = 0, r = 1000000000, ans = r;
    while (l <= r) {
        i64 mid = (l + r) / 2;
        if (ck(mid)) ans = mid, r = mid - 1;
        else l = mid + 1;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
