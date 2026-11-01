#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n, k;
vector<int> freq;

bool check(int mid) {
    i64 need = 0;
    for (int i = 1; i <= n; ++i) {
        if (freq[i] < mid) need += mid - freq[i];
        if (need > k) return false;
    }
    return need <= k;
}

void solve() {
    cin >> n >> k;
    freq.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        freq[x]++;
    }

    int l = 0, r = 1e9, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    i64 need = 0;
    for (int i = 1; i <= n; ++i) {
        if (freq[i] < ans) need += ans - freq[i];
    }

    i64 left = k - need;
    int cnt_ge = 0;
    for (int i = 1; i <= n; ++i) {
        if (freq[i] > ans) cnt_ge++;
    }

    i64 curlen = 1LL * ans * n + cnt_ge + min(left, (i64)n - cnt_ge) - n + 1;
    if (curlen < 0) curlen = 0;

    cout << curlen << '\n';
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
