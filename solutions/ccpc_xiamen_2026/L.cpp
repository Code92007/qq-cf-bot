#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll r,s;
        scanf("%d%lld%lld",&n,&r,&s);

        ll capacity=r-1+(s+2)/3;
        ll ans=0;
        vector<ll>zv;
        zv.reserve(n);

        for(int i=0;i<n;++i) {
            ll a,b;
            scanf("%lld%lld",&a,&b);
            if(b==0) {
                zv.push_back(a);
            }
            else {
                ans+=a;
                capacity+=(b-1)/3;
            }
        }

        sort(zv.begin(),zv.end(),greater<ll>());
        int take=static_cast<int>(
            min<ll>(capacity,static_cast<ll>(zv.size())));
        for(int i=0;i<take;++i) {
            ans+=zv[i];
        }

        printf("%lld\n",ans);
    }
    return 0;
}
