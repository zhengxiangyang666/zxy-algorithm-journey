#include <iostream>
#include <cstdio>
#include <map>
#include <vector>
using namespace std;

const int mod = 998244353;

int main() {
    int n, m;
    scanf("%d", &n);
    vector<int> pa(n), pb(n);
    for (int i = 0; i < n; ++i) scanf("%d", &pa[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &pb[i]);
    
    map<int, int> pf, qf;
    for (int i = 0; i < n; ++i) pf[pa[i]] = pb[i];
    
    scanf("%d", &m);
    vector<int> qc(m), qd(m);
    for (int i = 0; i < m; ++i) scanf("%d", &qc[i]);
    for (int i = 0; i < m; ++i) scanf("%d", &qd[i]);
    for (int i = 0; i < m; ++i) qf[qc[i]] = qd[i];
    
    // 检查可行性：Y中的每个质数在X中的指数必须不小于Y中的指数
    for (auto &[p, e] : qf) {
        if (pf[p] < e) {
            puts("0");
            return 0;
        }
    }
    
    // 计算答案
    long long ans = 1;
    for (auto &[p, e] : pf) {
        if (e > qf[p]) {   // qf[p]默认0（如果p不在Y中）
            ans = ans * 2 % mod;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
