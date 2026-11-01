#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        // 存储每个节点的最长路径长度 (dp值)
        vector<int> dp(n + 1);
        // 按长度分组
        map<int, vector<int>> layers;
        int max_len = -1, start = -1;

        // 第一阶段：对每个节点 i，查询全集，得到从 i 出发的最长路径长度
        for (int i = 1; i <= n; ++i) {
            cout << "? " << i << " " << n;
            for (int j = 1; j <= n; ++j) cout << " " << j;
            cout << endl;
            int ans;
            cin >> ans;
            dp[i] = ans;
            layers[ans].push_back(i);
            if (ans > max_len) {
                max_len = ans;
                start = i;
            }
        }

        // 第二阶段：从起点开始构建路径
        vector<int> path;
        vector<bool> vis(n + 1, false);
        int cur = start;
        path.push_back(cur);
        vis[cur] = true;
        int cur_len = max_len;

        while (cur_len > 1) {
            // 在长度为 cur_len-1 的节点中寻找 cur 的直接后继
            for (int candidate : layers[cur_len - 1]) {
                if (vis[candidate]) continue;   // 避免重复（防御）
                cout << "? " << cur << " 2 " << cur << " " << candidate << endl;
                int res;
                cin >> res;
                if (res == 2) {   // 存在边 cur -> candidate
                    path.push_back(candidate);
                    vis[candidate] = true;
                    cur = candidate;
                    cur_len--;
                    break;
                }
            }
        }

        // 输出答案
        cout << "! " << path.size();
        for (int v : path) cout << " " << v;
        cout << endl;
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<int> dp(n + 1);
        map<int, vector<int>> layers;
        int max_len = -1, start = -1;

        for (int i = 1; i <= n; ++i) {
            cout << "? " << i << " " << n;
            for (int j = 1; j <= n; ++j) cout << " " << j;
            cout << endl;
            int ans;
            cin >> ans;
            dp[i] = ans;
            layers[ans].push_back(i);
            if (ans > max_len) {
                max_len = ans;
                start = i;
            }
        }

        vector<int> path;
        int cur = start;
        path.push_back(cur);
        int cur_len = max_len;

        while (cur_len > 1) {
            for (int candidate : layers[cur_len - 1]) {
                cout << "? " << cur << " 2 " << cur << " " << candidate << endl;
                int res;
                cin >> res;
                if (res == 2) {
                    path.push_back(candidate);
                    cur = candidate;
                    cur_len--;
                    break;
                }
            }
        }

        cout << "! " << path.size();
        for (int v : path) cout << " " << v;
        cout << endl;
    }
    return 0;
}
