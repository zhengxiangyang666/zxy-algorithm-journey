#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1000005;
int n, m;
vector<vector<int>> a;
int q[MAXN];
bool check(int len) {
    vector<vector<int>> row_min(n + 1, vector<int>(m - len + 2));
    for (int i = 1; i <= n; ++i) {
        int head = 0, tail = -1;
        for (int j = 1; j <= m; ++j) {
            while (head <= tail && a[i][q[tail]] >= a[i][j]) --tail;
            q[++tail] = j;
            if (q[head] <= j - len) ++head;
            if (j >= len) {
                row_min[i][j - len + 1] = a[i][q[head]];
            }
        }
    }
    for (int j = 1; j <= m - len + 1; ++j) {
        int head = 0, tail = -1;
        for (int i = 1; i <= n; ++i) {
            while (head <= tail && row_min[q[tail]][j] >= row_min[i][j]) --tail;
            q[++tail] = i;
            if (q[head] <= i - len) ++head;
            if (i >= len) {
                int min_val = row_min[q[head]][j];
                if (min_val >= len) return true;
            }
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    a.assign(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> a[i][j];
        }
    }

    int l = 1, r = min(n, m), ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    cout << ans << endl;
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
