#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        if (k < abs(n - m) || k > max(n, m)) {
            cout << "-1\n";
            continue;
        }
        // 让 major 为数量多的字符，minor 为数量少的字符
        char major_char = (n >= m) ? '0' : '1';
        char minor_char = (n >= m) ? '1' : '0';
        int major_cnt = max(n, m);
        int minor_cnt = min(n, m);

        // 先输出 k 个 major
        for (int i = 0; i < k; ++i) {
            cout << major_char;
        }
        major_cnt -= k;

        // 交替输出 minor 和 major，直到 minor 用完
        while (minor_cnt > 0) {
            cout << minor_char;
            minor_cnt--;
            // 交换角色：输出一个 minor 后，如果还有 major，就输出一个 major
            if (major_cnt > 0) {
                cout << major_char;
                major_cnt--;
            }
        }

        // 输出剩余的 major
        while (major_cnt > 0) {
            cout << major_char;
            major_cnt--;
        }
        cout << '\n';
    }
    return 0;
}
