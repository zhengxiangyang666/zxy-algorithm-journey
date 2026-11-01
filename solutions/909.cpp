#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
i64 arr[MAXN];
i64 mx1[MAXN << 2], mn1[MAXN << 2], ans1[MAXN << 2];   // 维护 a[i] + i，答案取“前减后”
i64 mx2[MAXN << 2], mn2[MAXN << 2], ans2[MAXN << 2];   // 维护 a[i] - i，答案取“后减前”
void up(int i) {
    mx1[i] = max(mx1[i << 1], mx1[i << 1 | 1]);
    mn1[i] = min(mn1[i << 1], mn1[i << 1 | 1]);
    ans1[i] = max(max(ans1[i << 1], ans1[i << 1 | 1]), mx1[i << 1] - mn1[i << 1 | 1]);

    mx2[i] = max(mx2[i << 1], mx2[i << 1 | 1]);
    mn2[i] = min(mn2[i << 1], mn2[i << 1 | 1]);
    ans2[i] = max(max(ans2[i << 1], ans2[i << 1 | 1]), mx2[i << 1 | 1] - mn2[i << 1]);
}
void build(int l, int r, int i) {
    if (l == r) {
        mx1[i] = mn1[i] = arr[l] + l;
        mx2[i] = mn2[i] = arr[l] - l;
        ans1[i] = ans2[i] = 0;
    } else {
        int mid = (l + r) >> 1;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
}
void change(int jobp, i64 jobv, int l, int r, int i) {
    if (l == r) {
        mx1[i] = mn1[i] = jobv + jobp;
        mx2[i] = mn2[i] = jobv - jobp;
        ans1[i] = ans2[i] = 0;
    } else {
        int mid = (l + r) >> 1;
        if (jobp <= mid) {
            change(jobp, jobv, l, mid, i << 1);
        } else {
            change(jobp, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}
i64 queryAns() {
    return max(ans1[1], ans2[1]);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int _;
    cin >> _;
    while (_--) {
        int n, q;
        cin >> n >> q;
        for (int i = 1; i <= n; ++i) {
            cin >> arr[i];
        }
        build(1, n, 1);
        cout << queryAns() << '\n';
        for (int p; q--; ) {
            i64 x;
            cin >> p >> x;
            change(p, x, 1, n, 1);
            cout << queryAns() << '\n';
        }
    }
    return 0;
}
