#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define '\n'=endl;
void solve() {
    int n, k;
    cin >> n >> k;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    if (a[k] < 0) {
        cout << "NO" << endl;
        return;
    }
    i64 hp = a[k];
    int l = k - 1, r = k + 1;
    while (l >= 1 && r <= n) {
        i64 old_hp = hp;
        i64 sum = 0, mx = 0;
        int pos = r - 1;
        for (int i = r; i <= n; ++i) {
            sum += a[i];
            if (sum > mx) {
                mx = sum;
                pos = i;
            }
            if (sum < -hp) break;
        }
        if (pos >= r) {
            hp += mx;
            r = pos + 1;
        }
        else {
            break;
        }
        sum = 0, mx = 0;
        pos = l + 1;
        for (int i = l; i >= 1; --i) {
            sum += a[i];
            if (sum > mx) {
                mx = sum;
                pos = i;
            }
            if (sum < -hp) break;
        }
        if (pos <= l) {
            hp += mx;
            l = pos - 1;
        }
        else {
            break;
        }
        if (hp == old_hp) break;
    }
    if (l >= 1 && r <= n) cout << "NO" << endl;
    else cout << "YES" << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
