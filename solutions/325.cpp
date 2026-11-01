#include <bits/stdc++.h>
using namespace std;

void solve() {
    int l, r;
    cin >> l >> r;
    // 1. 找到最高不同位
    int k = -1;
    for (int i = 30; i >= 0; --i) {   // 因为 l,r < 2^30
        if (((l >> i) & 1) != ((r >> i) & 1)) {
            k = i;
            break;
        }
    }
    // 2. 构造 a, b
    int a = (1 << k) - 1;
    int b = (1 << k);
    int c = r;   // 先尝试取 r
    // 3. 保证 c 与 a,b 互不相同
    if (c == a || c == b) {
        c = l;
    }
    cout << a << ' ' << b << ' ' << c << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
