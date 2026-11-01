#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    string s;
    cin>>s;
    int cnt[26]={0};
    for(char c:s) cnt[c-'a']++;
    int n=s.size();
    string ans(n,' ');
    int l=0,r=n-1;
    int p=-1;
    for(int i=0;i<26;i++){
        while(cnt[i]>=2){
            ans[l++]=ans[r--]=char('a'+i);
            cnt[i]-=2;
        }
        if(cnt[i]==1){
            p=i;
            break;
        }
    }
    if(p!=-1){
        int mx=0;
        for(int i=p+1;i<26;i++) mx=max(mx,cnt[i]);
        if(mx==r-l){
            for(int i=0;i<26;i++){
                while(cnt[i]>=2){
                    ans[l++]=ans[r--]=char('a'+i);
                    cnt[i]-=2;
                }
            }
            ans[r--]=char('a'+p);
            cnt[p]=0;
            for(int i=0;i<26;i++){
                while(cnt[i]--) ans[l++]=char('a'+i);
            }
        }else{
            ans[r--]=char('a'+p);   // 奇数字母放右端，保证 ans >= rev(ans)
            cnt[p]=0;
            for(int i=0;i<26;i++){
                while(cnt[i]--) ans[l++]=char('a'+i);
            }
        }
    }
    cout<<ans<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
