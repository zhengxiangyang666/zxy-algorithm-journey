#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int lowbit(int x) { return x & -x; }
void add(int pos, int val, int n, i64 bit[]) {
    while (pos <= n) {
        bit[pos] += val;
        pos += lowbit(pos);
    }
}
i64 sum(int pos, i64 bit[]) {
    i64 res = 0;
    while (pos > 0) {
        res += bit[pos];
        pos -= lowbit(pos);
    }
    return res;
}
int digitSum(int x) {
    int s = 0;
    while (x) {
        s += x % 10;
        x /= 10;
    }
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        i64 bit[n + 2];
        memset(bit, 0, sizeof(bit));
        while (q--) {
            int op;
            cin >> op;
            if (op == 1) {
                int l, r;
                cin >> l >> r;
                add(l, 1, n, bit);
               add(r + 1, -1, n, bit);
            }
            else {
                int x;
                cin >> x;
                i64 cnt = sum(x, bit);
                if (cnt > 2) cnt = 2; 
                int ans = a[x];
                for (int i = 0; i < cnt; ++i) {
                    ans = digitSum(ans);
                }
                cout << ans << '\n';
            }
        }
    }
    return 0;
}
