#include<bits/stdc++.h>
using namespace std;
int a[300006];
int main()
{
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            a[i]+=i;
        }

        sort(a+1,a+1+n,greater<int>());

        for(int i=2;i<=n;i++) a[i]=min(a[i],a[i-1]-1);
        for(int i=1;i<=n;i++) cout<<a[i]<<" \n"[i==n];
    }
    return 0;
}


