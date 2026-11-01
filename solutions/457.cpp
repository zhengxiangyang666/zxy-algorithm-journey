#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
int mx[N], n;
int lowbit(int x) {
    return x & -x;
}

void add(int x, int p) {
    while (x <= n) {
        mx[x] = max(mx[x], p);
        x += lowbit(x);
    }
}

int query(int x) {
    int res = 0;
    while (x) {
        res = max(res, mx[x]);
        x -= lowbit(x);
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        vector<int> b(n + 1);
        for (int i = 1; i <= n; ++i) cin >> b[i];
        for (int i = 1; i <= n; ++i) mx[i] = 0;

        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            int k = query(b[i]);
            if (k == 1) ++ans;
            add(b[i], k + 1);
        }
        cout << ans << "\n";
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
int bit[N];   // 频次树状数组
int n;

int lowbit(int x) {
    return x & -x;
}

// 单点加1
void add(int x) {
    while (x <= n) {
        bit[x]++;
        x += lowbit(x);
    }
}

// 前缀和 [1, x]
int sum(int x) {
    int s = 0;
    while (x > 0) {
        s += bit[x];
        x -= lowbit(x);
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        vector<int> b(n + 1);
        for (int i = 1; i <= n; ++i) cin >> b[i];

        // 清空树状数组（不用 fill）
        for (int i = 1; i <= n; ++i) bit[i] = 0;

        long long ans = 0;
        for (int i = 1; i <= n; ++i) {
            // 比 b[i] 小的元素个数
            int cnt = sum(b[i] - 1);
            ans += cnt;
            add(b[i]);
        }
        cout << ans << "\n";
    }
    return 0;
}
