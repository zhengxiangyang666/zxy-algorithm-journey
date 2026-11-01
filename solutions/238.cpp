#include <iostream>
#include <vector>
#include <map>
#include <set>
using namespace std;

void solve() {
    int n, k, l, r;
    cin >> n >> k >> l >> r;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    set<int> s;
    map<int, int> b;

    // 预处理前 l 个元素（注意这里的 l 是长度下限）
    for (int i = 1; i <= l; i++) {
        if (b[a[i]]) {
            s.erase(b[a[i]]);
        }
        s.insert(b[a[i]] = i);
    }

    int L = 1, R = l;   // 左右指针，注意与输入 l, r 重名但原代码如此
    long long ans = 0;

    while (R <= n) {
        if (R - L + 1 > r) {   // 长度超过上限 r
            if (s.count(L)) s.erase(L);
            L++;
        }
        while (s.size() > k) {
            if (s.count(L)) s.erase(L);
            L++;
        }
        if (s.size() == k && R - L + 1 >= l) {
            int fir = *s.begin();
            fir = min(fir, R - l + 1);
            ans += fir - L + 1;
        }
        R++;
        if (R <= n) {
            if (b[a[R]]) {
                s.erase(b[a[R]]);
            }
            s.insert(b[a[R]] = R);
        }
    }
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
