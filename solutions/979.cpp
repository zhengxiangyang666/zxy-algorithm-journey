#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;
const int MAXT = 5000005;

int n, m;
pair<int,int> a[MAXN];
int root[MAXN];
int l[MAXT], r[MAXT];
i64 val[MAXT];
int tot;
int copy1[MAXN];
i64 copy2[MAXN];

int update(i64 pos, i64 v, i64 L, i64 R, int rt) {
    int cur = ++tot;
    l[cur] = l[rt];
    r[cur] = r[rt];
    if (L == R) {
        val[cur] = max(val[rt], v);
        return cur;
    }
    i64 mid = (L + R) >> 1;
    if (pos <= mid) l[cur] = update(pos, v, L, mid, l[rt]);
    else r[cur] = update(pos, v, mid + 1, R, r[rt]);
    val[cur] = max(val[l[cur]], val[r[cur]]);
    return cur;
}

i64 query(i64 ql, i64 L, i64 R, int rt) {
    if (!rt) return 0;
    if (ql <= L) return val[rt];
    i64 mid = (L + R) >> 1;
    if (ql > mid) return query(ql, mid + 1, R, r[rt]);
    return max(val[r[rt]], query(ql, L, mid, l[rt]));
}

void solve() {
    cin >> n >> m;
    i64 R = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].first >> a[i].second;
        R += a[i].first;
    }
    sort(a + 1, a + n + 1);
    for (int j = 0; j <= m; ++j) root[j] = 0;
    tot = 0;
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        int w = a[i].first, c = a[i].second;
        int cnt = 0;
        i64 last = 0;
        for (int j = c; j <= m; ++j) {
            i64 s = query(w - 1, 0, R, root[j - c]);
            if (s > 0 && s + w > last) {
                last = s + w;
                ans = max(ans, last);
                copy1[++cnt] = j;
                copy2[cnt] = s;
            }
        }
        for (int k = 1; k <= cnt; ++k) {
            root[copy1[k]] = update(copy2[k], copy2[k] + w, 0, R, root[copy1[k]]);
        }
        if (w == 1 && c <= m) {
            root[c] = update(0, 1, 0, R, root[c]);
            ans = max(ans, (i64)1);
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
