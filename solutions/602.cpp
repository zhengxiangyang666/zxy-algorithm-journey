#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 50005;
const int BIT = 30;

int treeBasis[MAXN << 2][BIT + 1];
int basis[BIT + 1];

void insert(int basis[], int num) {
    for (int i = BIT; i >= 0; --i) {
        if ((num >> i) & 1) {
            if (basis[i] == 0) {
                basis[i] = num;
                return;
            }
            num ^= basis[i];
        }
    }
}

void add(int jobi, int jobv, int l, int r, int i) {
    insert(treeBasis[i], jobv);
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (jobi <= mid) add(jobi, jobv, l, mid, i << 1);
    else add(jobi, jobv, mid + 1, r, i << 1 | 1);
}

void merge(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        for (int j = BIT; j >= 0; --j) {
            if (treeBasis[i][j] != 0) insert(basis, treeBasis[i][j]);
        }
        return;
    }
    int mid = (l + r) >> 1;
    if (jobl <= mid) merge(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) merge(jobl, jobr, mid + 1, r, i << 1 | 1);
}

int query(int jobl, int jobr, int m) {
    memset(basis, 0, sizeof(basis));
    merge(jobl, jobr, 1, m, 1);
    int ans = 0;
    for (int j = BIT; j >= 0; --j) {
        ans = max(ans, ans ^ basis[j]);
    }
    return ans;
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        int op;
        cin >> op;
        if (op == 1) {
            int jobi, jobv;
            cin >> jobi >> jobv;
            add(jobi, jobv, 1, m, 1);
        } else {
            int jobl, jobr;
            cin >> jobl >> jobr;
            cout << query(jobl, jobr, m) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
