#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXP = 20;

int n, m;
int a[MAXN];
int st[MAXN][MAXP];

int query(int l, int r) {
    int k = log2(r - l + 1);
    return st[l][k] & st[r - (1 << k) + 1][k];
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        st[i][0] = a[i];
    }

    for (int p = 1; (1 << p) <= n; ++p) {
        for (int i = 1; i + (1 << p) - 1 <= n; ++i) {
            st[i][p] = st[i][p - 1] & st[i + (1 << (p - 1))][p - 1];
        }
    }

    cin >> m;
    while (m--) {
        int l, k;
        cin >> l >> k;

        if (a[l] < k) {
            cout << -1 << ' ';
            continue;
        }

        int L = l, R = n, ans = l;
        while (L <= R) {
            int mid = (L + R) >> 1;
            if (query(l, mid) >= k) {
                ans = mid;
                L = mid + 1;
            } else {
                R = mid - 1;
            }
        }
        cout << ans << ' ';
    }
    cout << endl;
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
