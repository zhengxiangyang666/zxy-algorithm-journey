#include <iostream>
#include <cmath>   // for std::abs
using namespace std;

// 裴蜀定理：所有数的最大公约数即为最小正整数结果
// gcd函数保持与Java完全相同的递归逻辑，不做任何修改
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int n;
    cin >> n;
    int ans = 0;               // gcd(x, 0) = |x|
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        ans = gcd(abs(x), ans); // 先取绝对值，保证非负，与Java行为一致
    }
    cout << ans << endl;
    return 0;
}
