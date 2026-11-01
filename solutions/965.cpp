#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (i64)4e18;
const int N = 1e5 + 5;
int n, m;
i64 a[N], rest[N], nxt[N];   // 容量 / 剩余电量 / 下一个充电站位置
int idx[N];                  // 每类电瓶在 site 里走到第几个
vector<i64> site[N];         // 每类电瓶的充电站（升序）
pair<i64, int> st[N];        // 充电站 (位置, 电瓶)
set<pair<i64, int>> S;       // 按 nxt 排序的活电瓶

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int j = 0; j < m; j++) cin >> st[j].first >> st[j].second;
    sort(st, st + m);

    // 把每个站按它充的电瓶归类
    for (int i = 1; i <= n; i++) site[i].clear();
    for (int j = 0; j < m; j++) site[st[j].second].push_back(st[j].first);

    S.clear();
    i64 E = 0;                    // 当前总电量
    for (int i = 1; i <= n; i++) {
        rest[i] = a[i];
        idx[i] = 0;
        E += a[i];
        // 全图都没站的电瓶是次要电瓶，nxt=INF，永远排最后用
        nxt[i] = site[i].empty() ? INF : site[i][0];
        S.insert({nxt[i], i});
    }

    i64 pos = 0;                  // 车当前的位置
    for (int j = 0; j < m; j++) {
        i64 d = st[j].first - pos;
        if (E < d) break;         // 跑不到这个站，就停在 pos + E

        // 用掉 d：每次都从「下一个充电站最近」的电瓶里扣
        i64 need = d;
        while (need > 0) {
            auto it = S.begin();
            int b = it->second;
            i64 take = min(need, rest[b]);
            rest[b] -= take;
            need -= take;
            E -= take;
            if (rest[b] == 0) S.erase(it);
        }

        // 到站，把它充的那个电瓶充满
        pos = st[j].first;
        int b = st[j].second;
        if (rest[b] > 0) S.erase({nxt[b], b});
        E += a[b] - rest[b];
        rest[b] = a[b];

        // 该电瓶的下一个充电站顺延
        idx[b]++;
        nxt[b] = idx[b] < (int)site[b].size() ? site[b][idx[b]] : INF;
        S.insert({nxt[b], b});
    }
    cout << pos + E << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
