#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, V;
int cnt[MAXN << 2];
i64 sum[MAXN << 2];
i64 vals[MAXN];
vector<int> bucket[MAXN];

int getRank(const vector<i64>& all, i64 value) {
    return lower_bound(all.begin(), all.end(), value) - all.begin() + 1;
}

void up(int i) {
    cnt[i] = cnt[i << 1] + cnt[i << 1 | 1];
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void build(int l, int r, int i) {
    cnt[i] = sum[i] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
}

void addPoint(int pos, i64 val, int l, int r, int i) {
    if (l == r) {
        ++cnt[i];
        sum[i] += val;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) addPoint(pos, val, l, mid, i << 1);
    else addPoint(pos, val, mid + 1, r, i << 1 | 1);
    up(i);
}

i64 queryKthSum(int k, int l, int r, int i) {
    if (k <= 0) return 0;
    if (cnt[i] < k) return sum[i];
    if (l == r) return 1LL * k * vals[l];
    int mid = (l + r) >> 1;
    int rc = i << 1 | 1;
    if (cnt[rc] >= k) return queryKthSum(k, mid + 1, r, rc);
    return sum[rc] + queryKthSum(k - cnt[rc], l, mid, i << 1);
}

void solve() {
    cin >> n;
    vector<i64> x(n);
    vector<int> y(n);
    vector<i64> all;
    all.reserve(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
        all.push_back(x[i]);
    }
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    V = all.size();
    for (int i = 1; i <= V; ++i) vals[i] = all[i - 1];

    for (int i = 0; i <= n; ++i) bucket[i].clear();
    for (int i = 0; i < n; ++i) {
        int yy = y[i];
        if (yy > n) yy = n;
        if (yy < 0) continue;
        int pos = getRank(all, x[i]);
        bucket[yy].push_back(pos);
    }

    build(1, V, 1);

    vector<i64> F(n + 1, 0);
    for (int t = n; t >= 0; --t) {
        for (int pos : bucket[t]) {
            addPoint(pos, vals[pos], 1, V, 1);
        }
        F[t] = queryKthSum(t, 1, V, 1);
    }

    i64 staticAns = 0;
    for (int t = 1; t <= n; ++t) {
        staticAns = max(staticAns, F[t]);
    }

    vector<i64> prefF(n + 1, 0);
    prefF[0] = F[0];
    for (int t = 1; t <= n; ++t) {
        prefF[t] = max(prefF[t - 1], F[t]);
    }

    int m;
    cin >> m;
    while (m--) {
        i64 a, b;
        cin >> a >> b;
        i64 ans = staticAns;
        if (b >= 0) {
            int lim = (b > n ? n : (int)b);
            ans = max(ans, a + prefF[lim]);
        }
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
