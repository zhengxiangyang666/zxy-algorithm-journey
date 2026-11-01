#include <bits/stdc++.h>
using namespace std;

int n, k;
string s;
vector<int> a;

bool check(int x) {
    char last = 'R';   // 上一个强制格子的颜色，初始视为红色（方便统计）
    int cnt = 0;       // 需要的操作数
    for (int i = 0; i < n; ++i) {
        if (a[i] > x) {               // 只关心高惩罚格子
            if (s[i] == 'B' && last != 'B') {
                ++cnt;                // 新起一个蓝色段
            }
            last = s[i];              // 更新上一个强制格子颜色
        }
        // 注意：当 a[i] <= x 时，我们完全忽略，相当于它不存在
    }
    return cnt <= k;
}

void solve() {
    cin >> n >> k;
    cin >> s;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int lo = 0, hi = 1e9, ans = 1e9;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (check(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
