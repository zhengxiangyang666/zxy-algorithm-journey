#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m, l;
        cin >> n >> m >> l;
        vector<int> a(n);
        vector<bool> flash(l + 1, false);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            flash[a[i]] = true;
        }
        vector<int> d(m, 0);
        for (int sec = 1; sec <= l; ++sec) {
            // 对手增加当前最小值
            int min_idx = 0;
            for (int i = 1; i < m; ++i) {
                if (d[i] < d[min_idx]) min_idx = i;
            }
            d[min_idx]++;
            // 如果这一秒可以闪光，清零当前最大值
            if (flash[sec]) {
                int max_idx = 0;
                for (int i = 1; i < m; ++i) {
                    if (d[i] > d[max_idx]) max_idx = i;
                }
                d[max_idx] = 0;
            }
        }
        // 手动实现 max_element
        int ans = d[0];
        for (int i = 1; i < m; ++i) {
            if (d[i] > ans) ans = d[i];
        }
        cout << ans << '\n';
    }
    return 0;
}
