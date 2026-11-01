#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k, x;
        cin >> n >> k >> x;
        vector<int> a(n);
        for (int& i : a) cin >> i;
        a.push_back(-1e9);//占位 66
        a.push_back(1e9);
        n += 2;
        sort(a.begin(), a.end());

        int l = 0, r = x, ans = 0;
        while (l <= r) {
            int m = (l + r) >> 1, cnt = 0;
            a[0] = -m, a[n - 1] = x + m;
            for (int i = 1; i < n; ++i) {
                cnt += max(0, (a[i] - m) - (a[i - 1] + m) + 1);
                if (cnt >= k) break;
            }
            if (cnt >= k) {
                ans = m;
                l = m + 1;
            }
            else {
                r = m - 1;
            }
        }

        if (ans == 0) {
            for (int i = 0; i < k; ++i)
                cout << i << ' ';
            cout << '\n';
            continue;
        }

        a[0] = -ans, a[n - 1] = x + ans;
        int j = 0;
        for (int i = 1; i < n && k; ++i) {
            j = a[i - 1] + ans;         
            int limit = a[i] - ans;
            while (j <= limit && k) {
                cout << j << ' ';
                j++, k--;
            }
        }
        cout << '\n';
    }
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

struct Node {
    int pos;   // 位置
    int dist;  // 到最近朋友的距离
    int dir;   // 方向：-1 左，0 双向，1 右
};

// 全局比较函数
bool cmp(const Node& a, const Node& b) {
    return a.dist < b.dist;   // 使得堆顶是 dist 最大的节点
}

void solve() {
    int n, k, x;
    cin >> n >> k >> x;
    vector<int> a(n);
    for (int& v : a) cin >> v;

    // 排序并去重
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    n = a.size();

    int total_positions = x + 1;
    if (k > total_positions) {
        for (int i = 0; i <= x; i++) {
            cout << i << " \n"[i == x];
        }
        return;
    }

    // 使用函数指针的比较器
    priority_queue<Node, vector<Node>, decltype(&cmp)> pq(cmp);

    // 1. 每个朋友本身（距离0）
    for (int v : a) {
        pq.push({ v, 0, 0 });
    }

    // 2. 左端点 0
    if (a[0] != 0) {
        pq.push({ 0, a[0], 1 });
    }

    // 3. 右端点 x
    if (a.back() != x) {
        pq.push({ x, x - a.back(), -1 });
    }

    // 4. 相邻朋友之间的空隙
    for (int i = 1; i < n; i++) {
        int left = a[i - 1], right = a[i];
        int gap = right - left - 1;
        if (gap <= 0) continue;

        if (gap % 2 == 1) {
            int mid = (left + right) / 2;
            pq.push({ mid, mid - left, 0 });
        }
        else {
            int l = (left + right) / 2;
            int r = l + 1;
            pq.push({ l, l - left, -1 });
            pq.push({ r, right - r, 1 });
        }
    }

    vector<int> ans;
    for (int i = 0; i < k && !pq.empty(); i++) {
        Node cur = pq.top();
        pq.pop();
        ans.push_back(cur.pos);

        if (cur.dist == 0) continue;

        if (cur.dir != 0) {
            int new_pos = cur.pos + cur.dir;
            int new_dist = cur.dist - 1;
            if (new_dist > 0) {
                pq.push({ new_pos, new_dist, cur.dir });
            }
        }
        else {
            if (cur.dist - 1 > 0) {
                pq.push({ cur.pos - 1, cur.dist - 1, -1 });
                pq.push({ cur.pos + 1, cur.dist - 1, 1 });
            }
        }
    }

    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << " \n"[i == ans.size() - 1];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
