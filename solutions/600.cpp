#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1005;
const int BIT = 60;
struct Node {
    i64 st;
    int val;
} a[MAXN];
i64 basis[BIT + 1];
bool cmp(const Node& x, const Node& y) {
    return x.val > y.val;
}
bool insert(i64 x) {
    for (int i = BIT; i >= 0; --i) {
        if ((x >> i) & 1) {
            if (basis[i] == 0) {
                basis[i] = x;
                return true;
            }
            x ^= basis[i];
        }
    }
    return false;
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].st >> a[i].val;
    }
    sort(a + 1, a + n + 1, cmp);
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (insert(a[i].st)) ans += a[i].val;
    }

    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
