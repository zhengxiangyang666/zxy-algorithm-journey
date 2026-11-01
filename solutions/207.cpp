#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        vector<int> nx(n + 1, n + 1);
        vector<int> suf(n + 1, 0);

        for (int i = n - 1; i >= 0; --i) {
            if (s[i] == '(') {
                nx[i] = i;
                suf[i] = 1 + suf[i + 1];   // 直接计算当前及右侧 '(' 总数
            } else {
                nx[i] = nx[i + 1];
                suf[i] = 0 + suf[i + 1];   // 当前字符不是 '('，贡献0，加上右侧
            }
        }

        int ans = -1;
        for (int i = 0; i < n; ++i) {
            if (s[i] == ')' && nx[i] <= n) {
                int j = nx[i];
                int len = j - i;
                if (suf[j + 1] >= len) {
                    ans = max(ans, n - 2 * len);
                }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
