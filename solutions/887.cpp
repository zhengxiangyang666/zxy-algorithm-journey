#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005; 
int n;
string s;
int cnt1, cnt2, cnt3;

// 辅助数组，用来方便操作区间
int a[MAXN];
int sum[3];

// 区间合法性检查
bool check(int l, int r, int cur_cnt[3]) {
    int len = r - l + 1;
    for (int i = 0; i < 3; ++i) {
        // 容量 = 区间长度 - 左侧外边界如果等于 i - 右侧外边界如果等于 i
        int capacity = len - (a[l - 1] == i) - (a[r + 1] == i);
        if (2 * cur_cnt[i] - 1 > capacity) {
            return false;
        }
    }
    return true;
}

void solve() {
    cin >> n >> s;
    cnt1 = cnt2 = cnt3 = 0;
    char before = '0';
    bool flag = true;

    for (int i = 0; i < s.length(); i++) {
        if (s[i] == 'C') {
            cnt1++;
            if (before == s[i]) flag = false;
            before = s[i];
        } else if (s[i] == 'W') {
            cnt2++;
            if (before == s[i]) flag = false;
            before = s[i];
        } else {
            cnt3++;
            if (before == s[i]) flag = false;
            before = s[i];
        }
    }

    // 1. Beautiful 情况
    if (flag) {
        cout << "Beautiful" << endl;
        return;
    }

    // 2. Impossible 情况
    int mx = max(cnt1, max(cnt2, cnt3));
    if (mx > cnt1 + cnt2 + cnt3 - mx + 1) {
        cout << "Impossible" << endl;
        return;
    }

    // 3. 寻找最左冲突 L 和最右冲突 R
    for (int i = 1; i <= n; ++i) {
        if (s[i - 1] == 'C') a[i] = 0;
        else if (s[i - 1] == 'W') a[i] = 1;
        else a[i] = 2;
    }
    a[0] = -1;
    a[n + 1] = -1;

    int L = 1e9, R = -1;
    for (int i = 1; i < n; ++i) {
        if (a[i] == a[i + 1]) {
            L = min(L, i);
            R = max(R, i + 1);
        }
    }

    // 4. 双指针扩展寻找最小区间
    int bestL = L, bestR = R;
    int minLen = 1e9;

    // 先扣除 R 右侧的字符数量，让 sum 数组代表区间 [L, R] 的补集
    sum[0] = cnt1;
    sum[1] = cnt2;
    sum[2] = cnt3;
    for (int i = R + 1; i <= n; ++i) --sum[a[i]];

    int r = R;
    for (int l = 1; l <= L; ++l) {
        while (r <= n && !check(l, r, sum)) {
            ++r;
            if (r <= n) ++sum[a[r]];
        }
        if (r > n) break;

        if (r - l + 1 < minLen) {
            minLen = r - l + 1;
            bestL = l;
            bestR = r;
        }
        --sum[a[l]];
    }

    cout << "Possible" << endl;
    cout << bestL << " " << bestR << endl;

    // 5. 贪心构造重排区间内的字符
    int cnt[3] = {0};
    for (int i = bestL; i <= bestR; ++i) ++cnt[a[i]];

    int pre = a[bestL - 1];
    for (int i = bestL; i <= bestR; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (!cnt[j] || j == pre) continue;
            a[i] = j;
            --cnt[j];
            if (i == bestR || check(i + 1, bestR, cnt)) {
                pre = j;
                break;
            }
            ++cnt[j];
        }
        s[i - 1] = a[i] == 0 ? 'C' : a[i] == 1 ? 'W' : 'P';
    }
    cout << s << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    // cin >> T;  // 根据题目要求决定是否开启多组数据
    while (T--) {
        solve();
    }
    return 0;
}
