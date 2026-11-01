#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, q;
    cin >> n >> q;
    vector<i64> a(n);
    unordered_map<i64, int> cnt;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        cnt[a[i]]++;
    }

    int mex0 = 0;
    while (cnt[mex0] > 0) ++mex0;

    unordered_map<i64, int> avail = cnt;
    for (int v = 0; v < mex0; ++v) avail[v]--;

    int max_k = 2 * n;
    vector<int> ans(max_k + 1);

    for (int k = 0; k <= max_k; ++k) {
        unordered_map<i64, int> copycnt = cnt;
        int mex = 0;
        while (true) {
            if (copycnt[mex] > 0) {
                copycnt[mex]--;
                ++mex;
            } else if (copycnt[k - mex] > 0) {
                copycnt[k - mex]--;
                ++mex;
            } else {
                break;
            }
        }
        ans[k] = mex;
    }

    unordered_map<i64, int> cache;
    i64 xorsum = 0;

    for (int i = 0; i < q; ++i) {
        i64 k;
        cin >> k;
        int res;
        if (k <= max_k) {
            res = ans[k];
        } else if (cache.count(k)) {
            res = cache[k];
        } else {
            i64 y = k - mex0;
            if (avail.find(y) == avail.end() || avail[y] == 0) {
                res = mex0;
            } else {
                unordered_map<i64, int> copycnt = avail;
                int mex = mex0;
                while (true) {
                    if (copycnt[mex] > 0) {
                        copycnt[mex]--;
                        ++mex;
                    } else if (copycnt[k - mex] > 0) {
                        copycnt[k - mex]--;
                        ++mex;
                    } else {
                        break;
                    }
                }
                res = mex;
            }
            cache[k] = res;
        }
        xorsum ^= res;
    }
    cout << xorsum << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
