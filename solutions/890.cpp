#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200005;

int n, q;
ll A[MAXN], B[MAXN];
ll C[MAXN], D[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i <= n; i++) cin >> B[i];

    // 容量升序，速度降序
    sort(A + 1, A + n + 1);
    sort(B + 1, B + n + 1, greater<ll>());

    // 前缀和
    for (int i = 1; i <= n; i++) {
        C[i] = C[i - 1] + A[i];
        D[i] = D[i - 1] + B[i];
    }

    cin >> q;
    while (q--) {
        ll t;
        cin >> t;

        // 二分找最小的 ans 使得 A[ans] - t * B[ans] >= 0
        int l = 1, r = n, ans = n + 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (A[mid] - t * B[mid] >= 0) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        // 答案 = 没漏完的桶的总容量 - t * 总速度
        ll res = (C[n] - C[ans - 1]) - t * (D[n] - D[ans - 1]);
        cout << res << " ";
    }
    cout << "\n";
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
