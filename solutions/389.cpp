#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int a[MAXN];

void solve() {
    int n, x;
    cin >> n >> x;
    int posX = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] == x) posX = i;
    }

    int l = 1, r = n, last = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (a[mid] <= x) {
            last = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    if (a[last] == x) {
        cout << 0 << '\n';
    } else {
        cout << 1 << '\n' << last << ' ' << posX << '\n';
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
