 #include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    ll n, k;
    cin >> n >> k;
    ll mul = n + 1;   // 初始区间的左右端点之和
    ll sum = 0;       // 累计选中点的个数（加权）
    ll cur = 1;       // 当前层区间个数
    while (n >= k) {
        if (n & 1) sum += cur;   // 奇数长度，每个区间贡献一个中点
        n >>= 1;                 // 下一层区间长度
        cur <<= 1;               // 下一层区间个数翻倍
    }
    cout << mul * sum / 2 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
