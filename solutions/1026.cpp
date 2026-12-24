#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
int n,m;
string s,t;
void solve(){
    cin>>n>>m;
    cin>>s>>t;
    vector<int> w1,w2,pre1,pre2,suf1,suf2;
    vector<i64> ans1(n),ans2(m);
    for(int i=1;i<=n;i++){
        if(s[i-1]=='W') w1.push_back(i);
    }
    for(int i=1;i<=m;i++){
        if(t[i-1]=='W') w2.push_back(i);
    }
    for(int i=1;i<(int)w1.size();i++){
        pre1.push_back(w1[i]-w1[i-1]);
    }
    for(int i=1;i<(int)w2.size();i++){
        pre2.push_back(w2[i]-w2[i-1]);
    }
    sort(pre1.begin(),pre1.end());
    sort(pre2.begin(),pre2.end());
    int nn=pre1.size(),mm=pre2.size();
    suf1.resize(nn+1);
    suf2.resize(mm+1);
    for(int i=nn-1;i>=0;i--){
        suf1[i]=suf1[i+1]+pre1[i];
    }
    for(int i=mm-1;i>=0;i--){
        suf2[i]=suf2[i+1]+pre2[i];
    }
    int p1=0;
    for(int i=1;i<=n;i++){
        if(s[i-1]=='W'){
            p1=i;
        }else{
            if(w2.empty()) ans1[i-1]=p1?(i64)m+1:1;
            else if(p1==0){
                int pos=lower_bound(pre2.begin(),pre2.end(),i)-pre2.begin();
                i64 cnt=mm-pos;
                i64 span=(i64)w2.back()-w2[0]+i;
                i64 hole=(i64)suf2[pos]-(i64)i*cnt;
                ans1[i-1]=span-hole+1;
            }else{
                ans1[i-1]=max((i64)m,(i64)w2.back()+(i64)(i-1-p1))+1;
            }
        }
    }
    p1=0;
    for(int i=1;i<=m;i++){
        if(t[i-1]=='W'){
            p1=i;
        }else{
            if(w1.empty()) ans2[i-1]=p1?(i64)n+1:1;
            else if(p1==0){
                int pos=lower_bound(pre1.begin(),pre1.end(),i)-pre1.begin();
                i64 cnt=nn-pos;
                i64 span=(i64)w1.back()-w1[0]+i;
                i64 hole=(i64)suf1[pos]-(i64)i*cnt;
                ans2[i-1]=span-hole+1;
            }else{
                ans2[i-1]=max((i64)n,(i64)w1.back()+(i64)(i-1-p1))+1;
            }
        }
    }
    bool fst=true;
    for(int i=0;i<n;i++){
        if(s[i]=='R'){
            if(!fst) cout<<' ';
            fst=false;
            cout<<ans1[i];
        }
    }
    cout<<'\n';
    fst=true;
    for(int i=0;i<m;i++){
        if(t[i]=='R'){
            if(!fst) cout<<' ';
            fst=false;
            cout<<ans2[i];
        }
    }
    cout<<'\n';
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    int T;cin>>T;while(T--)solve();
    return 0;
}
