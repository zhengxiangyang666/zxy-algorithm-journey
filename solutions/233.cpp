#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+15;
int a[N];
map<int,int>mp;
signed main()
{
	int t;
	cin>>t;
	while(t--)
	{
		mp.clear();
		int n;
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			mp[a[i]]++;
		}
		queue<int>q1;
		priority_queue<int,vector<int>,greater<int> >q2;//为了找次大值我这里用的优先队列
		int sum=0;
		for(int i=1;i<=n;i++)
		{
			int k=mp[a[i]];
			if(k>1)
			{
				for(int j=1;j<=k/2;j++)
				{
					mp[a[i]]-=2;
//					cout<<a[i]<<" "<<mp[a[i]]<<"\n";
					q1.push(a[i]);
					sum+=a[i];
				}
			}	
			if(mp[a[i]])q2.push(a[i]);	
			mp[a[i]]=0;
		}	
		int last=0,ans=0;//last就是次大值
		if(q1.size()!=1) ans=sum*2;
		while(!q2.empty())
		{
			int x=q2.top();
			q2.pop();
	//		cout<<x<<" "<<last<<"\n";
			if(sum*2+last>x)
			{
				ans=max(ans,sum*2+last+x);
			}
			last=x;
		}
		cout<<ans<<"\n";
	}
	return 0;
}

