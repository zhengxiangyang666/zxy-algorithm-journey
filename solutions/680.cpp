#include <iostream>
#include <iomanip>   // for setw
using namespace std;

// 完全保持原Java gcd函数的写法：递归、三元、参数顺序不变
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int step, mod;
    while (cin >> step >> mod) {
        // 输出格式：每个数字右对齐10宽度，接着4个空格
        cout << setw(10) << step << setw(10) << mod << "    ";
        // 判断gcd是否为1
        if (gcd(step, mod) == 1) {
            cout << "Good Choice" << endl;
        } else {
            cout << "Bad Choice" << endl;
        }
        // 输出一个空格行（与原Java的 out.println(" ") 对应）
        cout << " " << endl;
    }
    return 0;
}
