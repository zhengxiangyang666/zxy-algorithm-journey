#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 17;
const int MAXS = 1 << MAXN;

int n;
int a[MAXN], b[MAXN];
bool dp[MAXN][MAXS];
unordered_map<string, int> id;

int popcnt(int x) {
    int cnt = 0;
    while (x) {
        cnt += x & 1;
        x >>= 1;
    }
    return cnt;
}

int getId(const string& s) {
    auto it = id.find(s);
    if (it != id.end()) return it->second;
    int newId = (int)id.size() + 1;
    id[s] = newId;
    return newId;
}

void solve() {
    id.clear();
    memset(dp, 0, sizeof(dp));

    cin >> n;
    for (int i = 0; i < n; ++i) {
        string x, y;
        cin >> x >> y;
        a[i] = getId(x);
        b[i] = getId(y);
    }

    int full = 1 << n;
    for (int i = 0; i < n; ++i) {
        dp[i][1 << i] = true;
    }

    for (int mask = 0; mask < full; ++mask) {
        for (int last = 0; last < n; ++last) {
            if (!(mask & (1 << last)) || !dp[last][mask]) continue;
            for (int nxt = 0; nxt < n; ++nxt) {
                if (mask & (1 << nxt)) continue;
                if (a[nxt] == a[last] || b[nxt] == b[last]) {
                    dp[nxt][mask | (1 << nxt)] = true;
                }
            }
        }
    }

    int ans = n;
    for (int mask = 0; mask < full; ++mask) {
        for (int last = 0; last < n; ++last) {
            if (dp[last][mask]) {
                int cnt = popcnt(mask);
                ans = min(ans, n - cnt);
            }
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
