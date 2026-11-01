能够解决任意子集异或最大最小的问题
2是高斯消元可以求第k大异或和
const int MAXN = 51;
const int BIT = 50;
long long arr[MAXN];
long long basis[BIT + 1];
int n;
// 向线性基中插入一个数，若成功增加基则返回 true
bool insert(long long num) {
    for (int i = BIT; i >= 0; i--) {
        if ((num >> i) & 1LL) {          // 判断第 i 位是否为 1
            if (basis[i] == 0) {
                basis[i] = num;
                return true;
            }
            num ^= basis[i];
        }
    }
    return false;
}
long long compute() {
    for (int i = 1; i <= n; i++) {
        insert(arr[i]);
    }
    long long ans = 0;
    for (int i = BIT; i >= 0; i--) {
        if ((ans ^ basis[i]) > ans) {
            ans ^= basis[i];
        }
    }
    return ans;
}

const int MAXN = 100001;
const int BIT = 50;
i64 arr[MAXN];
int n, len;
bool zero;
void swapArr(int a, int b) {
    i64 tmp = arr[a];
    arr[a] = arr[b];
    arr[b] = tmp;
}
void compute() {
    len = 1;
    for (int i = BIT; i >= 0; --i) {
        for (int j = len; j <= n; ++j) {
            if ((arr[j] & (1LL << i)) != 0) {
                swapArr(j, len);
                break;
            }
        }
        if ((arr[len] & (1LL << i)) != 0) {
            for (int j = 1; j <= n; ++j) {
                if (j != len && (arr[j] & (1LL << i)) != 0) {
                    arr[j] ^= arr[len];
                }
            }
            ++len;
        }
    }
    --len;
    zero = (len != n);
}
i64 query(i64 k) {
    if (zero && k == 1) return 0;
    if (zero) --k;
    if (k >= (1LL << len)) return -1;
    i64 ans = 0;
    for (int i = len, j = 0; i >= 1; --i, ++j) {
        if ((k & (1LL << j)) != 0) {
            ans ^= arr[i];
        }
    }
    return ans;
}
