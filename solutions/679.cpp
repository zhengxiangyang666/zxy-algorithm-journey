#include <iostream>
using namespace std;

// 完全保持原Java gcd函数的写法：递归、三元、参数顺序不变
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int cases;
    cin >> cases;
    for (int t = 1; t <= cases; ++t) {
        int n, a, b;
        cin >> n >> a >> b;
        cout << "Case #" << t << ": ";
        // 注意：整数除法自动向下取整，与Java行为一致
        if (((n / gcd(a, b)) & 1) == 1) {
            cout << "Yuwgna" << endl;
        } else {
            cout << "Iaka" << endl;
        }
    }
    return 0;
}
