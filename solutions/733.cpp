#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void askRange(int l, int r) {
    cout << "1 " << r - l + 1 << " 1 ";
    for (int i = l; i <= r; ++i) cout << i << " ";
    cout << endl;
}

void solve() {
    int n;
    cin >> n;

    askRange(2, n);
    int x;
    cin >> x;

    int l = 2, r = n;
    int ans = -1;   // 记录找到的端点
    while (l < r) {
        int mid = (l + r) >> 1;
        askRange(l, mid);
        int y;
        cin >> y;
        if (y == x) {
            ans = mid;   // 更新答案
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    // 如果循环中没有更新 ans（可能没进入 y==x 分支），则最终 l 即为答案
    if (ans == -1) ans = l;

    cout << "1 " << n - 1 << " " << ans << " ";
    for (int i = 1; i < ans; ++i) cout << i << " ";
    for (int i = ans + 1; i <= n; ++i) cout << i << " ";
    cout << endl;

    int y;
    cin >> y;
    cout << "-1 " << y << endl;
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
