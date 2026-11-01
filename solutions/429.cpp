#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int n;
int a[MAXN];
i64 cnt[10][100];

int len(int x) {
    if (!x) return 0;
    return len(x / 10) + 1;
}

int digit_sum(int x) {
    if (!x) return 0;
    return digit_sum(x / 10) + x % 10;
}

int last_k_sum(int x, int k) {
    if (!k) return 0;
    return last_k_sum(x / 10, k - 1) + x % 10;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        cnt[len(a[i])][digit_sum(a[i])]++;
    }

    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        int l = len(a[i]);
        int total = digit_sum(a[i]);

        for (int j = 1; j < l; ++j) {
            if (2 * j <= l) continue;
            int right_len = l - j;
            int right_sum = last_k_sum(a[i], right_len);
            int left_sum = total - right_sum;
            int diff_len = 2 * j - l;
            int diff_sum = left_sum - right_sum;
            ans += cnt[diff_len][diff_sum];
        }

        for (int j = 1; j < l; ++j) {
            if (2 * j <= l) continue;
            int left_len = j;
            int left_sum = last_k_sum(a[i], left_len);
            int right_sum = total - left_sum;
            int diff_len = 2 * j - l;
            int diff_sum = left_sum - right_sum;
            ans += cnt[diff_len][diff_sum];
        }
    }

    for (int i = 1; i <= n; ++i) {
        ans += cnt[len(a[i])][digit_sum(a[i])];
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
