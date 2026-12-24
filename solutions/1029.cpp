#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 5005;
const int MOD = 998244353;
int n;
i64 f[MAXN];
int dp[MAXN][MAXN];
i64 bell[MAXN];
string s;

void solve(){
    cin>>n>>s;
    f[0]=1; f[1]=0; f[2]=1;
    for(int i=3;i<=n;i++) f[i]=(f[i-2]+f[i-3])%MOD;
    dp[0][0]=1;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=i;j++)
            dp[i][j]=((i64)dp[i-1][j]*j+dp[i-1][j-1])%MOD;
    i64 ways=1;
    int x0=0, x1=0;
    for(int i=0;i<n;){
        int l=i;
        while(i+1<n && s[i]!=s[i+1]) i++;
        int L=i-l+1;
        if(L>=2) ways=ways*f[L]%MOD;
        else if(s[i]=='0') x0++;
        else x1++;
        i++;
        while(i<n-1 && s[i]==s[i+1]){
            if(s[i]=='0') x0++;
            else x1++;
            i++;
        }
    }
    int m=max(x0,x1);
    for(int i=0;i<=m;i++){
        bell[i]=0;
        for(int j=0;j<=i;j++) bell[i]=(bell[i]+dp[i][j])%MOD;
    }
    ways=ways*bell[x0]%MOD*bell[x1]%MOD;
    cout<<2*n-x0-x1<<' '<<ways<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--) solve();
    return 0;
}
