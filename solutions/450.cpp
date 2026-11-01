#include <bits/stdc++.h>
using namespace std;
long long t,n,m;
long long gcd(long long x,long long y) { return y == 0 ? x : gcd(y, x % y); }

int main()
{
	scanf("%lld",&t);
	while(t--)
	   {
	   	scanf("%lld%lld",&n,&m);
	   	long long num=n%m,ans=0,c=m,d=n%m,k=gcd(c,d);
	   	c/=k;
		while(c%2==0)c/=2;
	   	if(c>1&&n%m!=0)
	   	    {
	   	   	printf("-1\n");
	   	   	continue;
			}
		while(num!=0)
		   {
		   	while(num<m)ans+=num,num*=2;
			num-=m;
		   }
		printf("%lld\n",ans);
	   }
    return 0;
}
