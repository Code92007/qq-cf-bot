#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    vector<int>a((size_t)n*m);
    ll ans=0;
    for(int&v:a) {
        scanf("%d",&v);
        ans+=v;
    }
    for(int j=0;j+1<m;++j) {
        ll cnt=0;
        for(int i=0;i<n;++i) {
            cnt+=a[(size_t)i*m+j];
            ll take=min<ll>(cnt,a[(size_t)i*m+j+1]);
            cnt-=take;
            ans-=take;
        }
    }
    printf("%lld\n",ans);
}
