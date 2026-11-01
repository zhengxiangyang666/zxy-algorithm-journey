#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2e5 + 5;
struct Node{
    int val,cnt;
};
int popcnt(int x) {
    int cnt = 0;
    while (x) {
        cnt++;
        x /= 10;
    }
    return cnt;
}
int get0(int x) {
    int cnt = 0;
    while (x % 10 == 0){
        x /= 10;
    cnt++;
}
    return cnt;
}
bool  cmp(const Node& x, const Node& y) {
    return x.cnt > y.cnt;
}
void solve() {
    int n, m;
    cin >> n >> m;
    vector<Node>a(n);
    int ans = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i].val;
        ans += popcnt(a[i]);
        a[i].cnt = get0(a[i]);
    }
    sort(a.begin(), a.end(), cmp);
    int sum = 0;
    for (int i = 0; i < a.size(); i+=2) {
        sum += a[i].cnt;
    }
    cout << ((ans - sum) >= m+1? "Sasha" : "Anna") << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--)
    solve();
    return 0;
}
