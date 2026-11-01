#include<bits/stdc++.h>
#define N 250005
#define int long long
using namespace std;
int n,q,a[N],s[N][3];
signed main(){
    int T;
    scanf("%lld",&T);
    while(T--){
        scanf("%lld%lld",&n,&q);
        int cnt=0;
        for(int i=1;i<=n;i++)
            scanf("%lld",&a[i]);
        for(int i=1;i<=n;i++){
            int cnt=0,tmp=a[i];
            while(tmp)cnt++,tmp>>=1;
            s[i][0]=s[i-1][0]+cnt-(a[i]-(1<<cnt-1)<=1);
            s[i][1]=s[i-1][1]+(a[i]-(1<<cnt-1)==1);
        }
        while(q--){
            int l,r;
            scanf("%lld%lld",&l,&r);
            printf("%lld\n",s[r][0]-s[l-1][0]+(s[r][1]-s[l-1][1])/2);
        }
    }
}

