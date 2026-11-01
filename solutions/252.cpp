#include<bits/stdc++.h>
using namespace std;

int32_t main() {
    cin.tie(0); cout.tie(0); ios_base::sync_with_stdio(0);
    int tc;
    cin >> tc;
    while(tc--) {
        int n, x;
        string s;
        cin >> n >> x >> s;
        x--; // 转为 0-index
        if(x == 0 || x == n-1) {
            cout << "1\n";
            continue;
        }
        int inf = 1e9;
        int lf = -inf, rg = inf;
        for(int i = x-1; i >= 0; i--)
            if(s[i] == '#') { lf = i; break; }
        for(int i = x+1; i < n; i++)
            if(s[i] == '#') { rg = i; break; }
        if(lf == -inf && rg == inf) {
            cout << "1\n";
            continue;
        }
        // 选项1：min(x+1, n-rg+1)
        int opt1 = x+1;
        if(n - rg + 1 < opt1) opt1 = n - rg + 1;
        // 选项2：min(lf+2, n-x)
        int opt2 = lf+2;
        if(n - x < opt2) opt2 = n - x;
        // 答案取 max
        int ans = opt1;
        if(opt2 > ans) ans = opt2;
        cout << ans << '\n';
    }
    return 0;
}
