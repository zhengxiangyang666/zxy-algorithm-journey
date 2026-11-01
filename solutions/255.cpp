#include <bits/stdc++.h>
using namespace std;

int n, N; // N = 2n+1

// 基本查询：返回集合 v 中恰好出现一次的不同值的个数
int ask(const vector<int>& v) {
    cout << "? " << v.size();
    for (int x : v) cout << ' ' << x;
    cout << endl;
    int res; cin >> res;
    
    return res;
}

// 返回前 p 个位置中包含目标值的个数 (0,1,2,3)
int qry(int p) {
    if (p == 0) return 0;          // 空前缀
    if (p == N) return 3;          // 全数组
    vector<int> L, R;
    for (int i = 1; i <= p; ++i) L.push_back(i);
    for (int i = p+1; i <= N; ++i) R.push_back(i);
    int x = ask(L), y = ask(R);
    if (x > y) return 1;
    if (x < y) return 2;
    // x == y : 0 或 3，用 (p-x) 奇偶性区分
    return ((p - x) & 1) ? 3 : 0;
}

void solve() {
    cin >> n;
    N = 2 * n + 1;
    vector<int> pos(3);
    for (int t = 1; t <= 3; ++t) {
        int l = 0, r = N;
        int ans = N;                // ans 记录最终答案
        while (l <= r) {
            int mid = (l + r) / 2;
            if (qry(mid) >= t) {
                ans = mid;          // 满足条件，记录候选答案
                r = mid - 1;        // 继续向左寻找更小的合法位置
            } else {
                l = mid + 1;        // 向右寻找
            }
        }
        pos[t-1] = ans;
    }
    cout << "! " << pos[0] << ' ' << pos[1] << ' ' << pos[2] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}
