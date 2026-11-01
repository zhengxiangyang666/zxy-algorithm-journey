
long long fast_pow(long long base, long long exp, long long mod) {
    base %= mod;
    long long res = 1;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}
long long inv_mod(long long a, long long mod) {
    return fast_pow(a, mod - 2, mod);
}
