#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (i64)4e18;

struct Node {
    int cur;
    vector<i64> L, R;
};

int n;
vector<Node> a;

struct Cmp {
    bool operator()(int i, int j) const {
        return a[i].R[a[i].cur] > a[j].R[a[j].cur];
    }
};

void solve() {
    cin >> n;
    a.resize(n + 1);

    i64 maxn = -INF;

    for (int i = 1; i <= n; ++i) {
        int k;
        cin >> k;
        i64 x1, x2;
        cin >> x1 >> x2;

        vector<i64> len(k);
        i64 sum = 0;
        for (int j = 0; j < k; ++j) {
            cin >> len[j];
            sum += len[j];
        }

        a[i].cur = 0;
        a[i].L.push_back(x1);
        a[i].R.push_back(x2 - sum);

        i64 pre = 0;
        for (int j = 0; j < k; ++j) {
            pre += len[j];
            a[i].L.push_back(x1 + pre);
            a[i].R.push_back(x2 - sum + pre);
        }

        maxn = max(maxn, a[i].L[0]);
    }

    priority_queue<int, vector<int>, Cmp> pq;
    for (int i = 1; i <= n; ++i) pq.push(i);

    i64 ans = 0;
    while (!pq.empty()) {
        int id = pq.top();
        pq.pop();

        i64 curR = a[id].R[a[id].cur];
        if (curR > maxn) ans = max(ans, curR - maxn);

        if (a[id].cur < (int)a[id].R.size() - 1) {
            ++a[id].cur;
            maxn = max(maxn, a[id].L[a[id].cur]);
            pq.push(id);
        }
        else {
            break;
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
