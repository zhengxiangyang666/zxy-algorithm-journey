#include <bits/stdc++.h>
using namespace std;
const int N=55;
int c[N][N],t,n,k;
	int main() 
{
  	for(int i=0;i<=50;i++)
  	{
      	c[i][0]=c[i][i]=1;
        for(int j=1;j<i;j++) c[i][j]=c[i-1][j]+c[i-1][j-1];
    }
	cin>>t; 
	while(t--) 
	{
		cin>>n>>k;
    	int len=__lg(n),ans=0;
    	for (int i=1;i<=len-1;i++)
		{
        	for(int j=0;j<=i;j++)
			{
          	  	if(i+j+1>k) ans+=c[i][j]; 
        	}
    	}
    	if(len+1>k) ans++;
    	cout<<ans<<endl;
	}
	return 0;
}


