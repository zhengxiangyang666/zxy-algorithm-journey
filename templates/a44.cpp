//老编号=(新+s-1)%n+1
//s表示当前被杀的编号 s=(k-1)%n+1
//化简得到 老=(新+k-1)%n+1
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int compute(int n, int k) {
    int ans = 1;
    for (int c = 2; c <= n; ++c) {
        ans = (ans + k - 1) % c + 1;
    }
    return ans;
}

void solve() {
    int n, k;
    cin >> n >> k;
    cout << compute(n, k) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
