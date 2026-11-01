#include <bits/stdc++.h>
using namespace std;

using i64 = long long;   // 按你要求用 i64

const int MAXN = 2e5 + 5;
int n, k;
int arr[MAXN];
i64 suf[MAXN], minsuf[MAXN];

// 检查是否存在：前缀和 >= 0 且 中间段和 >= 0（第三段非空）
bool check() {
    suf[n] = minsuf[n] = arr[n];
    for (int i = n - 1; i >= 1; --i) {
        suf[i] = suf[i + 1] + arr[i];
        minsuf[i] = min(minsuf[i + 1], suf[i]);
    }

    i64 s = 0;
    for (int i = 1; i + 2 <= n; ++i) {
        s += arr[i];
        // 合并判断：前缀非负 且 存在非负中间段
        if (s >= 0 && suf[i + 1] >= minsuf[i + 2])
            return true;
    }
    return false;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) cin >> arr[i];

    // 转换为 ±1
    for (int i = 1; i <= n; ++i)
        arr[i] = (arr[i] <= k ? 1 : -1);

    // ---------- 情况1：前缀 + 后缀 非负 ----------
    int left_pos = n + 1, right_pos = -1;
    i64 sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += arr[i];
        if (sum >= 0) {
            left_pos = i;
            break;
        }
    }
    sum = 0;
    for (int i = n; i >= 1; --i) {
        sum += arr[i];
        if (sum >= 0) {
            right_pos = i;
            break;
        }
    }
    if (left_pos + 1 < right_pos) {
        cout << "YES\n";
        return;
    }

    // ---------- 情况2：前缀 + 中间 ----------
    if (check()) {
        cout << "YES\n";
        return;
    }

    // ---------- 情况3：中间 + 后缀（反转数组） ----------
    reverse(arr + 1, arr + n + 1);
    if (check()) {
        cout << "YES\n";
        return;
    }

    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
