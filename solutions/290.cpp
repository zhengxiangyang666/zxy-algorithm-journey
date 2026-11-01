#include <iostream>
#include <vector>
using namespace std;

int main() {
    int tt;
    cin >> tt;
    while (tt--) {
        int n;
        cin >> n;
        vector<int> a;
        a.push_back(-1e9);          // 左边界哨兵
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            if (a.back() != x)      // 去重
                a.push_back(x);
        }
        a.push_back(-1e9);          // 右边界哨兵

        int ans = 0;
        for (int i = 1; i < (int)a.size() - 1; ++i) {
            if (a[i-1] < a[i] && a[i] > a[i+1])
                ++ans;
        }
        cout << ans << '\n';
    }
    return 0;
}
