#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int lowbit(int x){ return x & -x; }

void solve(){
    int n;
    cin >> n;
    vector<i64> s(n + 1);
    int i = 1;
    while(i <= n){
        i64 x;
        cin >> x;
        s[i] = s[i - 1] + x;
        i++;
    }
    i = 1;
    while(i <= n){
        if(s[i] < 0){ cout << "Impossible\n"; return; }
        i++;
    }

    vector<i64> c(s.begin() + 1, s.end());
    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());
    vector<int> bit(c.size() + 1);
    int m = (int)c.size();

    i64 ans = 0;
    i = n;
    while(i >= 1){
        int r = (int)(lower_bound(c.begin(), c.end(), s[i]) - c.begin()) + 1;
        int j = r - 1;
        while(j > 0){ ans += bit[j]; j -= lowbit(j); }
        j = r;
        while(j <= m){ bit[j]++; j += lowbit(j); }
        i--;
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
