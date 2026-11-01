#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int BASE = 499;          // 进制数（质数）

i64 powArr[MAXN];              // powArr[i] = BASE^i
i64 hashArr[MAXN];             // hashArr[i] = s[0..i] 的前缀哈希

// 构建字符串 s 的哈希表
void buildHash(const string& s) {
    int n = (int)s.size();
    powArr[0] = 1;
    for (int i = 1; i < n; ++i) powArr[i] = powArr[i - 1] * BASE;

    hashArr[0] = s[0] - 'a' + 1;
    for (int i = 1; i < n; ++i) {
        hashArr[i] = hashArr[i - 1] * BASE + (s[i] - 'a' + 1);
    }
}

// 获取子串 s[l..r] 的哈希值（闭区间）
i64 getHash(int l, int r) {
    if (l == 0) return hashArr[r];
    // 公式：前缀[r] - 前缀[l-1] * BASE^(r-l+1)
    return hashArr[r] - hashArr[l - 1] * powArr[r - l + 1];
}

// 计算整个字符串 t 的哈希值（直接累乘）
i64 getStrHash(const string& s) {
    i64 res = 0;
    for (char c : s) res = res * BASE + (c - 'a' + 1);
    return res;
}

void solve() {
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();

    if (m > n) {
        cout << -1 << endl;
        return;
    }

    buildHash(s);
    i64 target = getStrHash(t);

    // 滑动窗口，比较每个长度为 m 的子串哈希
    for (int l = 0, r = m - 1; r < n; ++l, ++r) {
        if (getHash(l, r) == target) {
            cout << l << endl;
            return;
        }
    }

    cout << -1 << endl;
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
