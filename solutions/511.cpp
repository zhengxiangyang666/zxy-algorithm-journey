#include<bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> cnt(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        cnt[p]++;
    }
    cnt[0] = 1;
    sort(cnt.begin(), cnt.end());
    int fir = 0;
    while (fir <= n && cnt[fir] == 0) fir++;
    
    priority_queue<int> pq;
    for (int i = n; i >= fir; i--) {
        pq.push(cnt[i] - (n - i) - 1);
    }
    
    int ans = n - fir + 1;
    int spread = 0;
    while (!pq.empty() && pq.top() > spread) {
        spread++;
        int x = pq.top();
        pq.pop();
        pq.push(x - 1);
        ans++;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
