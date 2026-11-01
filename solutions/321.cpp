#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];

    multiset<int> A(a.begin(), a.end());
    multiset<int> B(b.begin(), b.end());

    while (!B.empty()) {
        int x = *B.rbegin();          // 当前 B 中的最大值
        auto it = A.find(x);
        if (it != A.end()) {
            // 匹配成功，从 A 和 B 中各删除一个
            A.erase(it);
            // 用 find 方式删除 B 中的一个 x
            B.erase(B.find(x));
        } else {
            // 无法匹配，尝试拆分
            if (B.size() == n || x == 1) {
                cout << "No\n";
                return;
            }
            // 拆分 x
            B.erase(B.find(x));       // 删除原来的 x
            int left = x / 2;
            int right = x - left;
            B.insert(left);
            B.insert(right);
        }
    }
    cout << (A.empty() ? "Yes\n" : "No\n");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
