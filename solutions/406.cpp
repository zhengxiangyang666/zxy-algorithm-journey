#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> path, other;   // 都不包含顶点2
    // 初始主链：3 .. n
    for (int i = 3; i <= n; ++i) path.push_back(i);
    // 副链为空
    // 输出初始树
    for (int i = 1; i < n; ++i) cout << i << ' ' << i + 1 << '\n';
    int q;
    cin >> q;
    while (q--) {
        int d;
        cin >> d;
        int target_len = d - 1;        // 主链需要的长度
        int cur_len = path.size();
        if (cur_len == target_len) {
            cout << "-1 -1 -1\n";
        }
        else if (cur_len < target_len) {
            int diff = target_len - cur_len;          // 需要从副链移动多少个节点
            int u = other[other.size() - diff];
            int v1 = other[other.size() - diff - 1];
            int v2 = path.empty() ? 2 : path.back();
            cout << u << ' ' << v1 << ' ' << v2 << '\n';
            // 移动节点
            for (int i = 0; i < diff; ++i) {
                path.push_back(other.back());
                other.pop_back();
            }
        }
        else {
            int diff = cur_len - target_len;          // 需要从主链移动多少个节点
            int u = path[path.size() - diff];
            int v1 = path[path.size() - diff - 1];
            int v2 = other.empty() ? 2 : other.back();
            cout << u << ' ' << v1 << ' ' << v2 << '\n';
            // 移动节点
            for (int i = 0; i < diff; ++i) {
                other.push_back(path.back());
                path.pop_back();
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
