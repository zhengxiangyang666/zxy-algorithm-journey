#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    int N = n * m;
    vector<int> cnt(N + 1, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            if (x > 0) cnt[x]++;
        }
    }
    vector<int> freq;
    for (int i = 1; i <= N; i++) {
        if (cnt[i]) freq.push_back(cnt[i]);
    }
    sort(freq.begin(), freq.end(), greater<int>());
    int type = freq.size();
    vector<i64> prefixcnt(type + 1, 0), prefix(type + 1, 0);
    for (int i = 0; i < type; i++) {
        prefixcnt[i + 1] = prefixcnt[i] + freq[i];
        prefix[i + 1] = prefix[i] + 1LL * i * freq[i];
    }
    int sum = prefixcnt[type];
    i64 ans = LLONG_MAX;
    for (int k = 0; k <= type; k++) {
        i64 modify = 1LL * a * (sum - prefixcnt[k]);
        i64 clear = 1LL * b * (prefix[k] + 1LL * k * (N - sum)); // 修正：补上 0 像素的透明成本
        ans = min(ans, modify + clear);
    }
    cout << ans << '\n';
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
