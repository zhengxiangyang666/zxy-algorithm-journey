const int MAXV = 10000000;          
vector<int> primes;                 // 存质数
bool is_composite[MAXV + 1];        // 标记合数，false为质数

void sieve() {                      // 线性筛
    for (int i = 2; i <= MAXV; ++i) {
        if (!is_composite[i]) {
            primes.push_back(i);
        }
        for (int p : primes) {
            if ((long long)i * p > MAXV) break;
            is_composite[i * p] = true;
            if (i % p == 0) break;  // 核心：每个合数只被最小质因子筛掉
        }
    }
}

const int MAXV = 10000000;          
vector<int> primes;                 // 存质数
int min_factor[MAXV + 1];           // 记录每个数的最小质因子

void sieve() {
    for (int i = 2; i <= MAXV; ++i) {
        if (min_factor[i] == 0) {   // i 是质数
            min_factor[i] = i;      // 质数的最小质因子是它自己
            primes.push_back(i);
        }
        for (int p : primes) {      // 用已知质数筛合数
            if (p > min_factor[i] || (long long)i * p > MAXV) break;
            min_factor[i * p] = p;  // p 是合数 i*p 的最小质因子
        }
    }
}
