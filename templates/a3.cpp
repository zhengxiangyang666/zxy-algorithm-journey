#include <bits/stdc++.h>
using namespace std;

int lowbit(int x) { return x & -x; }

void add(int pos, int val, int n, long long bit[]) {
    while (pos <= n) {
        bit[pos] += val;
        pos += lowbit(pos);
    }
}

long long sum(int pos, long long bit[]) {
    long long res = 0;
    while (pos > 0) {
        res += bit[pos];
        pos -= lowbit(pos);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<int, int>> a(n + 1);
        for (int i = 1; i <= n; ++i) {
            cin >> a[i].first >> a[i].second;
        }

        // 离散化：收集所有端点值（允许重复，后续排序去重）
        vector<int> all;
        for (int i = 1; i <= n; ++i) {
            all.push_back(a[i].first);
            all.push_back(a[i].second);
        }
        sort(all.begin(), all.end());
        all.erase(unique(all.begin(), all.end()), all.end());
        int M = all.size();

        // 映射到 1..M
        for (int i = 1; i <= n; ++i) {
            a[i].first = lower_bound(all.begin(), all.end(), a[i].first) - all.begin() + 1;
            a[i].second = lower_bound(all.begin(), all.end(), a[i].second) - all.begin() + 1;
        }

        // 按左端点排序
        sort(a.begin() + 1, a.begin() + n + 1);

        // 树状数组
        vector<long long> bit(M + 2, 0);
        long long ans = 0;
        for (int i = 1; i <= n; ++i) {
            int r = a[i].second;
            long long less = sum(r - 1, bit.data());
            ans += (i - 1) - less;
            add(r, 1, M, bit.data());
        }
        cout << ans << '\n';
    }
    return 0;
}3

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 10005;
const int MAXK = 505;
const int MAXH = 5500;
二维树状数组
int arr[MAXN];
int tree[MAXH + 1][MAXK + 1];
int n, k;

int lowbit(int x) {
    return x & -x;
}

void update(int x, int y, int v) {
    int i = x;
    while (i <= MAXH) {
        int j = y;
        while (j <= k + 1) {
            tree[i][j] = max(tree[i][j], v);
            j += lowbit(j);
        }
        i += lowbit(i);
    }
}

int queryMax(int x, int y) {
    int ans = 0;
    int i = x;
    while (i > 0) {
        int j = y;
        while (j > 0) {
            ans = max(ans, tree[i][j]);
            j -= lowbit(j);
        }
        i -= lowbit(i);
    }
    return ans;
}

int compute() {
    for (int i = 1; i <= n; ++i) {
        for (int j = k; j >= 0; --j) {
            int v = arr[i] + j;
            int dp = queryMax(v, j + 1) + 1;
            update(v, j + 1, dp);
        }
    }
    return queryMax(MAXH, k + 1);
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    cout << compute() << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
