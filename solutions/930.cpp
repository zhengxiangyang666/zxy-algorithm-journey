#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 998244353;

vector<int> arr;
int m, rk[MAXN];
i64 back[MAXN];
i64 sum[MAXN << 2];
int cnt[MAXN << 2];
i64 inv[MAXN];

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
    cnt[i] = cnt[i << 1] + cnt[i << 1 | 1];
}
void build(int l, int r, int i) {
    sum[i] = 0;
    cnt[i] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
}
void add(int val, int posl, int posr, int i) {   
    if (posl == posr) {
        sum[i] += back[val];
        cnt[i] += 1;
        return;
    }
    int mid = (posl + posr) >> 1;
    if (val <= mid) add(val, posl, mid, i << 1);
    else            add(val, mid + 1, posr, i << 1 | 1);
    up(i);
}
i64 querySum(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return sum[i];
    int mid = (l + r) >> 1;
    i64 ans = 0;
    if (jobl <= mid) ans += querySum(jobl, jobr, l, mid, i << 1);
    if (jobr > mid)  ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans;
}
int findkth(int k, int l, int r, int i) {        // 第 k 小所在 rank
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (cnt[i << 1] >= k) return findkth(k, l, mid, i << 1);
    else                  return findkth(k - cnt[i << 1], mid + 1, r, i << 1 | 1);
}
i64 getv(int k) {                                // 第 k 小的值
    if (k <= 0 || k > cnt[1]) return 0;
    return back[findkth(k, 1, m, 1)];
}
i64 pref(int k) {                                // 前 k 小的值之和
    if (k <= 0) return 0;
    return querySum(1, findkth(k, 1, m, 1), 1, m, 1);
}

void solve() {
    cin >> m;
    arr.assign(m + 1, 0);
    for (int i = 1; i <= m; ++i) cin >> arr[i];

    vector<int> sorta = arr;
    sort(sorta.begin() + 1, sorta.end());
    for (int i = 1; i <= m; ++i) {
        rk[i] = lower_bound(sorta.begin() + 1, sorta.end(), arr[i]) - sorta.begin();
        back[rk[i]] = arr[i];
    }

    build(1, m, 1);
    for (int i = 1; i <= m; ++i) {
        add(rk[i], 1, m, 1);
        if (i < 3) continue;

        i64 ans = LLONG_MAX;
        int l = 1, r = i;
        while (l <= r) {
            int mid = (l + r) >> 1;
            i64 L = (i64)(mid - 1) * getv(mid - 1) - pref(mid - 1);
            i64 R = querySum(1, m, 1, m, 1) - pref(mid) - (i64)(i - mid) * getv(mid + 1);
            ans = min(ans, max(L, R));
            if (L >= R) r = mid - 1;
            else l = mid + 1;
        }

        cout << ans % MOD * inv[i - 2] % MOD << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    inv[1] = 1;
    for (int i = 2; i < MAXN; ++i) {
        inv[i] = (MOD - MOD / i * inv[MOD % i] % MOD) % MOD;
    }

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
