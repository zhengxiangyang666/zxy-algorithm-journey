#include <bits/stdc++.h>
using namespace std;

const int MAXN = 150005;
int tree[MAXN][10];
int pass[MAXN];
int en[MAXN];
int cnt;

void build() {
    for (int i = 1; i <= cnt; ++i) {
        memset(tree[i], 0, sizeof(tree[i]));
        pass[i] = 0;
        en[i] = 0;
    }
    cnt = 1;
}

void insertPos(const vector<int>& pos, int m) {
    int cur = 1;
    pass[cur]++;
    for (int i = 0; i < m; ++i) {
        int path = pos[i];
        if (tree[cur][path] == 0) {
            tree[cur][path] = ++cnt;
        }
        cur = tree[cur][path];
        pass[cur]++;
    }
    en[cur]++;
}

int queryAns(const vector<int>& a, int m) {
    int cur = 1;
    int ans = 0;
    for (int i = 0; i < m; ++i) {
        int path = a[i];
        if (tree[cur][path] == 0) {
            break;
        }
        cur = tree[cur][path];
        ans = i + 1;
    }
    return ans;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> a[i][j];
            --a[i][j];
        }
    }
    build();
    for (int j = 0; j < n; ++j) {
        vector<int> pos(m);
        for (int i = 0; i < m; ++i) {
            pos[a[j][i]] = i;
        }
        insertPos(pos, m);
    }
    for (int i = 0; i < n; ++i) {
        cout << queryAns(a[i], m) << (i == n - 1 ? '\n' : ' ');
    }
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
