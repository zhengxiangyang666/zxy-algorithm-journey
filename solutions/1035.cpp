#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

int t;

void solve1(){
    cin >> t;
    while(t--){
        int x; cin >> x;
        int v = x - 1;
        int a[20] = {};
        for(int i = 1; i <= 15; i++)
            a[i - 1] = (v >> (i - 1)) & 1;
        int S = 0;
        for(int i = 1; i <= 15; i++)
            if(a[i - 1]) S ^= i;
        for(int k = 0; k < 4; k++)
            a[15 + k] = (S >> k) & 1;
        a[19] = a[15] ^ a[16] ^ a[17] ^ a[18];
        vector<int> s;
        for(int i = 0; i < 20; i++)
            if(a[i]) s.push_back(i + 1);
        cout << s.size() << "\n";
        if(!s.empty())
            for(int i = 0; i < (int)s.size(); i++)
                cout << s[i] << " \n"[i + 1 == (int)s.size()];
    }
}

void solve2(){
    cin >> t;
    while(t--){
        int n; cin >> n;
        int a[20] = {};
        for(int i = 0; i < n; i++){
            int e; cin >> e;
            a[e - 1] = 1;
        }
        int d = a[15] ^ a[16] ^ a[17] ^ a[18] ^ a[19];
        if(!d){
            int sr = a[15] | (a[16] << 1) | (a[17] << 2) | (a[18] << 3);
            int sp = 0;
            for(int i = 1; i <= 15; i++)
                if(a[i - 1]) sp ^= i;
            int T = sr ^ sp;
            if(T) a[T - 1] ^= 1;
        }
        int v = 0;
        for(int i = 1; i <= 15; i++)
            v |= a[i - 1] << (i - 1);
        cout << v + 1 << "\n";
    }
}

int main(){
    string s;
    cin >> s;
    if(s == "first") solve1();
    else solve2();
    return 0;
}
