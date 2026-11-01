#include <iostream>
#include <vector>
using namespace std;

void solve() {
    int n, x, y;
    cin >> n >> x >> y;
    --x; --y;                              // 转为 0-based
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        a[(x + i) % n] = i % 2;            // 交替赋值 0,1
    }
    if (n % 2 == 1 || (x - y) % 2 == 0) {  // 需要修改的条件
        a[x] = 2;
    }
    for (int i = 0; i < n; ++i) {
        cout << a[i] << " \n"[i == n-1];
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
