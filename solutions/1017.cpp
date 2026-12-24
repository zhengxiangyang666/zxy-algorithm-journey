#include <bits/stdc++.h>
using namespace std;

const int N = (1 << 6) - 1;
const int SZ = 200005;
string s;
int m;
int allow[SZ];
int mask1[64], mask2[64];

bool ok() {
    for (int t = 1; t <= N; ++t)
        if (mask1[t] < mask2[t]) return 0;
    return 1;
}

void put(int i, int j, int d) {
    for (int t = 0; t <= N; ++t)
        if (t >> j & 1) mask1[t] += d;
    int rest = N ^ allow[i];
    for (int sub = rest;; sub = (sub - 1) & rest) {
        mask2[allow[i] | sub] += d;
        if (sub == 0) break;
    }
}

void solve() {
    cin >> s >> m;
    map<int, int> cnt;
    for (int i = 0; i < (int)s.size(); ++i) cnt[s[i] - 'a']++;
    int n = s.size();
    for (int i = 1; i <= n; ++i) allow[i] = N;
    for (int i = 0; i < m; ++i) {
        int pos;
        string ss;
        cin >> pos >> ss;
        allow[pos] = 0;
        for (int j = 0; j < (int)ss.size(); ++j) allow[pos] |= 1 << (ss[j] - 'a');
    }
    for (int t = 0; t <= N; ++t) {
        int cur = 0;
        for (int j = 0; j < 6; ++j)
            if (t >> j & 1) cur += cnt[j];
        mask1[t] = cur;
        mask2[t] = 0;
    }
    for (int t = 0; t <= N; ++t)
        for (int i = 1; i <= n; ++i)
            if ((t & allow[i]) == allow[i]) mask2[t]++;
    if (!ok()) {
        cout << "Impossible\n";
        return;
    }
    string ans;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 6; ++j) {
            if (!(allow[i] >> j & 1)) continue;
            if (mask1[1 << j] == 0) continue;
            put(i, j, -1);
            if (ok()) { ans += char('a' + j); break; }
            put(i, j, 1);
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

const int N = 200005;
const int INF = 1e9;
int n, L;
i64 a[N << 1], b[N << 2];

bool chk(int len) {
    int mx = -INF, l = 1, r = 1;
    for (int i = 1; i <= 2 * n; ++i) {
        while (l <= 4 * n && b[l] < a[i] - len) l++;
        while (r <= 4 * n && b[r] <= a[i] + len) r++;
        mx = max(mx, l - i);
        if (r - i - 1 < mx) return 0;
    }
    return 1;
}

void solve() {
    cin >> n >> L;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i) cin >> b[i];
    sort(b + 1, b + n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] += L;
        a[n + i] = a[i] + L;
    }
    for (int i = 1; i <= 3 * n; ++i) b[i + n] = b[i] + L;
    int ans = L / 2;
    int lo = 0, hi = L / 2;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (chk(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
