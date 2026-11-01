#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// 递归构造点集
// 参数：
//   need   : 还需要构造的合法点对数量
//   startX : 当前行可用的最小 x 坐标（防止与之前的点共线或共列）
//   startY : 当前行的 y 坐标
// 返回值：一个包含若干点的 vector，这些点之间恰好产生 need 对合法点对
vector<pair<ll, ll>> build(ll need, ll startX, ll startY) {
    if (need == 0) {
        return {};   // 不需要任何点
    }
    // 找到最大的 m 使得 m*(m-1)/2 <= need
    ll m = 0;
    while (m * (m - 1) / 2 <= need) {
        ++m;
    }
    --m;   // 现在 m 就是满足条件的最大值

    // 当前行放置 m 个点，y 坐标固定为 startY，
    // x 坐标从 startX 开始连续递增
    vector<pair<ll, ll>> points;
    for (ll x = startX; x < startX + m; ++x) {
        points.emplace_back(x, startY);
    }

    // 剩余需要构造的对数
    ll remaining = need - m * (m - 1) / 2;
    // 递归构造下一行，x 起始坐标增加 m+1，y 坐标增加 1，
    // 保证新行的所有点与当前行既不同行也不同列
    auto rest = build(remaining, startX + m + 1, startY + 1);

    // 合并结果
    points.insert(points.end(), rest.begin(), rest.end());
    return points;
}
void solve() {
    ll k;
    cin >> k;

    if (k == 0) {
        // 特判：需要 0 对，只放一个点即可
        cout << "1\n69 52\n";
        return;
    }

    auto ans = build(k, 0, 0);
    cout << ans.size() << '\n';
    for (auto [x, y] : ans) {
        cout << x << ' ' << y << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
