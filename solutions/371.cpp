#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    int val, id;
};

// 升序比较（用于峰值组）
bool cmp1(const Node& a, const Node& b) {
    return a.val < b.val;
}

// 降序比较（用于非峰值组）
bool cmp2(const Node& a, const Node& b) {
    return a.val > b.val;
}

void solve() {
    int n;
    cin >> n;
    vector<int> p(n), ans(n);
    vector<Node> va, vb;

    for (int i = 0; i < n; ++i) cin >> p[i];

    for (int i = 1; i < n; i += 2) {
        va.push_back({p[i], i});
    }
    for (int i = 0; i < n; i += 2) {
        vb.push_back({p[i], i});
    }

    bool flag = false;
    for (auto &node : vb) {
        if (node.val == n) { flag = true; break; }
    }
    if (flag) swap(va, vb);

    sort(va.begin(), va.end(), cmp1);   // 升序
    sort(vb.begin(), vb.end(), cmp2);   // 降序

    int cur = n;
    for (auto &node : va) {
        ans[node.id] = cur--;
    }
    cur = 1;
    for (auto &node : vb) {
        ans[node.id] = cur++;
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}我的风格
