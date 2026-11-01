void sieve() {
    vector<bool> is_prime(MAXV + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAXV; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j <= MAXV; j += i)
                is_prime[j] = false;
        }
    }
}找到素数
vector<int> get_divisors(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}得到因子
void sieve() {
    vector<int> primes;
    for (int i = 2; i < MAXN; ++i) {
        if (!lp[i]) {
            lp[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > lp[i] || 1LL * i * p >= MAXN) break;
            lp[i * p] = p;
        }
    }
}找到每个数字的最小质数因子
