#include<bits/stdc++.h>
using namespace std;
typedef long long ll;//一定要开long long
int t; ll n;
int main(){
    scanf("%d",&t); 
    while(t--){
        scanf("%lld",&n);
        ll ans=1; 
        while(n!=0){ 
            ll m=n%10;
            ans*=(m+1)*(m+2)>>1ll;
            n/=10;
        }
        printf("%lld\n",ans); 
    } 
    return 0 ; 
}

