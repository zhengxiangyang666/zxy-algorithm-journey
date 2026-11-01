#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    int n;
    cin>>n;
    vector<i64> a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    bool allZero=true;
    for(i64 x:a) if(x!=0){ allZero=false; break; }
    if(allZero){ cout<<"NO"<<endl; return; }
    vector<i64> pos,neg;
    for(i64 x:a){
        if(x<0) neg.push_back(x);
        else pos.push_back(x);
    }
    cout<<"YES"<<endl;
    i64 sum=0;
    int i=0,j=0;
    for(int k=0;k<n;k++){
        if(sum>=0 && i<(int)neg.size()){
            cout<<neg[i++]<<' ';
            sum+=neg[i-1];
        }else{
            cout<<pos[j++]<<' ';
            sum+=pos[j-1];
        }
    }
    cout<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
