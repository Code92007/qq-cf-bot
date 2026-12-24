#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,k;
        scanf("%d%d%d",&n,&m,&k);
        vector<int>a(n);
        vector<tuple<int,int,int>>rules;
        for(int i=0,x,y,z;i<m;++i) {
            scanf("%d%d%d",&x,&y,&z);
            --x;
            --y;
            a[x]|=z;
            a[y]|=z;
            rules.emplace_back(x,y,z);
        }
        bool ok=true;
        for(auto [x,y,z]:rules) {
            if((a[x]&a[y])!=z) {
                ok=false;
            }
        }
        ll ans=0;
        for(int x:a) {
            ans+=x;
        }
        printf("%lld\n",(ok?ans:-1));
    }
}
