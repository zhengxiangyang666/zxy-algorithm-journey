#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 2e5 + 10;

// cnt_in[k] : 需要接收 2^k 颗糖的人数
// cnt_out[k]: 需要给出 2^k 颗糖的人数
int cnt_in[40], cnt_out[40];
ll a[N];

void solve() {
    // 初始化计数数组
    memset(cnt_in, 0, sizeof cnt_in);
    memset(cnt_out, 0, sizeof cnt_out);
    
    int n;
    scanf("%d", &n);
    ll sum = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        sum += a[i];
    }
    
    // 平均数必须为整数
    if (sum % n != 0) {
        puts("No");
        return;
    }
    ll avg = sum / n;
    
    // 对每个人处理
    for (int i = 1; i <= n; i++) {
        ll d = a[i] - avg;      // 净变化量 = 给出 - 接收
        if (d == 0) continue;   // 可以内部配对，不影响统计
        
        // 处理 d > 0 的情况 (应该净给出)
        if (d > 0) {
            // lowbit(d) = d & -d
            ll low = d & -d;
            ll v = d + low;      // 候选的 2^x
            // 判断 v 是否是 2 的幂
            if (v & (v - 1)) {
                puts("No");
                return;
            }
            // 给出幂次 = log2(v)  接收幂次 = log2(low)
            int out = __builtin_ctzll(v);   // 末尾零个数即指数
            int in  = __builtin_ctzll(low);
            cnt_out[out]++;
            cnt_in[in]++;
        } 
        // 处理 d < 0 的情况 (应该净接收)
        else {
            ll d2 = -d;          // 取绝对值
            ll low = d2 & -d2;
            ll v = d2 + low;
            if (v & (v - 1)) {
                puts("No");
                return;
            }
            int out = __builtin_ctzll(low);  // 注意：此时给出的是 low
            int in  = __builtin_ctzll(v);    // 接收的是 v
            cnt_out[out]++;
            cnt_in[in]++;
        }
    }
    
    // 检查每个幂次的给出人数和接收人数是否相等
    for (int i = 0; i <= 32; i++) {
        if (cnt_in[i] != cnt_out[i]) {
            puts("No");
            return;
        }
    }
    puts("Yes");
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) solve();
    return 0;
}
