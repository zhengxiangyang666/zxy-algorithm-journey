#include<bits/stdc++.h>
#define int long long
using namespace std;
int a[200005];
int pre[200005];
signed main(){
    ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        int sum = 0;
        for(int i = 1; i <= n; i++){
        	cin >> a[i];
        	sum += a[i];
        	pre[i] = pre[i - 1] + a[i]; 
		}
        int maxl = LLONG_MIN;
        int maxn = LLONG_MIN;
        for(int r = 1; r <= n; r++){
            int vall = r - r * r + pre[r - 1];
            maxl = max(maxl, vall);
            int valr = r * r + r - pre[r];
            maxn = max(maxn, maxl + valr);
        }
        int ans = sum + max(maxn, 0ll);
        cout << ans << '\n';
    }
    
    return 0;
}

