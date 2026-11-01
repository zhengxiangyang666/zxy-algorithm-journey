#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int n;
int a[MAXN];        // a[i]：第 i 个开关同时影响的另一盏灯
int idg[MAXN];      // 入度
bool tag[MAXN];     // 灯的状态，true 表示还亮着
queue<int> q;
vector<int> ans;    // 记录要按的开关

void solve() {
    cin >> n;

    // 初始化
    for (int i = 1; i <= n; ++i) {
        idg[i] = 0;
        tag[i] = false;
    }
    ans.clear();

    // 读入灯的状态：'1' 表示亮，'0' 表示灭
    for (int i = 1; i <= n; ++i) {
        char ch;
        cin >> ch;
        tag[i] = (ch == '1');
    }

    // 读入 a[i]，并统计入度
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        idg[a[i]]++;
    }

    // 拓扑排序：从入度为 0 的点开始剥树
    while (!q.empty()) q.pop();
    for (int i = 1; i <= n; ++i) {
        if (idg[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int x = q.front();
        q.pop();
        int y = a[x];

        idg[y]--;
        if (tag[x]) tag[y] = !tag[y];   // 按 x 会翻转 y
        if (idg[y] == 0) q.push(y);

        if (tag[x]) {
            tag[x] = false;
            ans.push_back(x);
        }
    }

    // 处理剩下的环
    for (int i = 1; i <= n; ++i) {
        if (idg[i] && tag[i]) {         // 只从有亮灯的环开始
            vector<int> ansa, ansb;
            int nw = i;
            bool flag = false;

            do {
                idg[nw]--;
                if (tag[nw]) flag = !flag;
                if (flag) ansa.push_back(nw);
                else ansb.push_back(nw);
                nw = a[nw];
            } while (idg[nw]);

            if (flag) {                 // 环上亮灯数为奇数，无解
                cout << -1 << endl;
                return;
            }

            // 两种互补方案取较小者
            if (ansa.size() < ansb.size()) {
                ans.insert(ans.end(), ansa.begin(), ansa.end());
            } else {
                ans.insert(ans.end(), ansb.begin(), ansb.end());
            }
        }
    }

    // 输出答案
    cout << ans.size() << endl;
    for (int e : ans) cout << e << ' ';
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
