#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;

int n, k;
int a[MAXN];
int cnt1[MAXN], fir1[MAXN];   // 正序：覆盖 a[0..i] 的最少段数 / 首段右端（含 a[0]）
int cnt2[MAXN], las2[MAXN];   // 逆序：覆盖 a[i..n-1] 的最少段数 / 末段左端（含 a[n-1]）
i64 sum[MAXN];

bool check(i64 x) {
    for (int i = 0; i < n; ++i)
        if (a[i] > x) return false;

    int l = 0;                                   // 正序：l 只往右走
    for (int i = 0; i < n; ++i) {
        while (sum[i + 1] - sum[l] > x) ++l;
        if (l == 0) { cnt1[i] = 1; fir1[i] = i; }
        else { cnt1[i] = cnt1[l - 1] + 1; fir1[i] = fir1[l - 1]; }
    }

    int r = n - 1;                               // 逆序：r 只往左走
    for (int i = n - 1; i >= 0; --i) {
        while (sum[r + 1] - sum[i] > x) --r;
        if (r == n - 1) { cnt2[i] = 1; las2[i] = i; }
        else { cnt2[i] = cnt2[r + 1] + 1; las2[i] = las2[r + 1]; }
    }

    for (int i = 0; i < n; ++i) {                // 切线 (i, i+1)
        i64 tot = cnt1[i];                       // 前弧 a[0..i]
        if (i < n - 1) {
            tot += cnt2[i + 1];                  // 后弧 a[i+1..n-1]
            i64 left  = sum[fir1[i] + 1];             // 含 a[0] 那一段
            i64 right = sum[n] - sum[las2[i + 1]];    // 含 a[n-1] 那一段
            if (left + right <= x) --tot;        // 接缝并得起来：省一段
        }
        if (tot <= k) return true;
    }
    return false;
}

void solve() {
    int m;
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum[i + 1] = sum[i] + a[i];
    }

    i64 l = 1, r = sum[n], ans = -1;
    while (l <= r) {
        i64 mid = (l + r) >> 1;
        if (check(mid)) { ans = mid; r = mid - 1; }
        else l = mid + 1;
    }
    cout << sum[n] + ans * (m - 1) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
