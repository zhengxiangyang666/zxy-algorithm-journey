#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int spf[N];
//最小质因子
void sieve() {
    for (int i = 2; i < N; ++i) spf[i] = i;
    for (int i = 2; i * i < N; ++i)
        if (spf[i] == i)
            for (int j = i * i; j < N; j += i)
                if (spf[j] == j) spf[j] = i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        // 检查初始是否非递减
        bool nondec = true;
        for (int i = 1; i < n; ++i) if (a[i-1] > a[i]) { nondec = false; break; }
        if (nondec) {
            cout << "Bob\n";
            continue;
        }

        // 检查是否存在有两个不同质因子的数
        bool two = false;
        for (int x : a) {
            if (x == 1) continue;
            int p = spf[x];
            while (x % p == 0) x /= p;
            if (x > 1) { two = true; break; }
        }
        if (two) {
            cout << "Alice\n";
            continue;
        }

        // 剩下全是质数幂（含1），构造质因子数组
        vector<int> b(n);
        for (int i = 0; i < n; ++i) {
            if (a[i] == 1) b[i] = 1;
            else b[i] = spf[a[i]];
        }
        bool bdec = true;
        for (int i = 1; i < n; ++i) if (b[i-1] > b[i]) { bdec = false; break; }
        cout << (bdec ? "Bob\n" : "Alice\n");
    }
    return 0;
}
