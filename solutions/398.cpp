#include <iostream>
using namespace std;
typedef long long ll;

void solve() {
    int k, x, a;
    cin >> k >> x >> a;
    ll sum = 0;                     // 累计所需本金（假设一直输的情况）
    for (int i = 1; i <= x + 1; ++i) {
        sum += sum / (k - 1) + 1;   // 下一次必须下注的金额
        if (sum > a) {              // 本金不够支撑到第 x+1 次
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
