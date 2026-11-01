#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string s1, s2;
    cin >> s1 >> s2;
    int n = s1.size();
    int t, q;
    cin >> t >> q;

    vector<int> locked(n, 0);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    int diff = 0;

    for (int i = 0; i < n; ++i) {
        if (s1[i] != s2[i]) ++diff;
    }

    for (int cur = 1; cur <= q; ++cur) {
        // 解锁到期的位置
        while (!pq.empty() && pq.top().first <= cur) {
            auto [time, pos] = pq.top(); pq.pop();
            if (locked[pos] == time) {
                locked[pos] = 0;
                if (s1[pos] != s2[pos]) ++diff;
            }
        }

        int type;
        cin >> type;

        if (type == 1) {
            int pos;
            cin >> pos;
            --pos;
            if (locked[pos] == 0 && s1[pos] != s2[pos]) --diff;
            locked[pos] = cur + t;
            pq.push({cur + t, pos});
        } 
        else if (type == 2) {
            int a, p1, b, p2;
            cin >> a >> p1 >> b >> p2;
            --p1; --p2;

            // 自己交换自己，什么也不做
            if (p1 == p2 && a == b) continue;

            // 交换前，减去这两个位置可能造成的贡献
            if (locked[p1] == 0 && s1[p1] != s2[p1]) --diff;
            if (locked[p2] == 0 && s1[p2] != s2[p2]) --diff;

            // 获取交换前的字符
            char c1 = (a == 1 ? s1[p1] : s2[p1]);
            char c2 = (b == 1 ? s1[p2] : s2[p2]);

            // 执行交换
            if (a == 1) s1[p1] = c2; else s2[p1] = c2;
            if (b == 1) s1[p2] = c1; else s2[p2] = c1;

            // 交换后，加上新的贡献（如果解锁且不等）
            if (locked[p1] == 0 && s1[p1] != s2[p1]) ++diff;
            if (locked[p2] == 0 && s1[p2] != s2[p2]) ++diff;
        } 
        else { // type == 3
            cout << (diff == 0 ? "YES" : "NO") << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
