#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
int main() {
    ll n;
    int k;
    scanf("%lld%d",&n,&k);
    ll e1=0,e2=0,e3=0;
    for(int i=0;i<k;++i) {
        ll s;
        scanf("%lld",&s);
        s%=mod;
        e3=(e3+e2*s)%mod;
        e2=(e2+e1*s)%mod;
        e1=(e1+s)%mod;
    }
    n%=mod;
    ll ans=((n*n%mod-2)*e2%mod-2*e2%mod*e2%mod+
             n*e3%mod)%
            mod;
    printf("%lld\n",(ans+mod)%mod*332748118%mod);
}
