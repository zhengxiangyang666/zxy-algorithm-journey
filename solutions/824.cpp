#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int LOG = 20;

int n;
i64 a[MAXN], sum[MAXN];
int st_max[MAXN][LOG], st_min[MAXN][LOG];
int lg[MAXN];

void build_st() {
    for (int i = 1; i <= n; ++i) {
        st_max[i][0] = a[i];
        st_min[i][0] = a[i];
    }
    for (int j = 1; (1 << j) <= n; ++j) {
        for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
            st_max[i][j] = max(st_max[i][j - 1], st_max[i + (1 << (j - 1))][j - 1]);
            st_min[i][j] = min(st_min[i][j - 1], st_min[i + (1 << (j - 1))][j - 1]);
        }
    }
    lg[1] = 0;
    for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;
}

pair<int, int> query(int l, int r) {
    int k = lg[r - l + 1];
    int mx = max(st_max[l][k], st_max[r - (1 << k) + 1][k]);
    int mn = min(st_min[l][k], st_min[r - (1 << k) + 1][k]);
    return {mx, mn};
}

bool check(int l, int r, int idx) {
    if (l > r) return false;
    i64 s = sum[r] - sum[l - 1];
    if (s <= a[idx]) return false;
    auto [mx, mn] = query(l, r);
    return mx != mn;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        sum[i] = sum[i - 1] + a[i];
    }

    if (n == 1) {
        cout << -1 << endl;
        return;
    }

    build_st();

    for (int i = 1; i <= n; ++i) {
        int best = -1;

        int l = 1, r = i - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (check(mid, i - 1, i)) {
                best = i - mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        l = i + 1;
        r = n;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (check(i + 1, mid, i)) {
                if (best == -1 || mid - i < best) best = mid - i;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        cout << best;
        if (i < n) cout << ' ';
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
