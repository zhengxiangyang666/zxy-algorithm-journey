适合n较小
const int MAXN = 20;
long long C[MAXN + 1][MAXN + 1];
void buildCombTable(int maxN) {
    for (int i = 0; i <= maxN; ++i) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; ++j)
            C[i][j] = C[i-1][j-1] + C[i-1][j];
    }
}

int main() {
    buildCombTable(20);
    cout << "C(20,10) = " << C[20][10] << endl;
    return 0;
}
#include <iostream>
using namespace std;

const int MAXN = 300000;
const long long MOD = 1000000007;
long long fac[MAXN + 1], invfac[MAXN + 1];

long long modpow(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

void init() {
    fac[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fac[i] = fac[i-1] * i % MOD;
    invfac[MAXN] = modpow(fac[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) invfac[i-1] = invfac[i] * i % MOD;
}

long long comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * invfac[k] % MOD * invfac[n-k] % MOD;
}

int main() {
    init();
    cout << comb(300000, 100) << endl;
    return 0;
}
