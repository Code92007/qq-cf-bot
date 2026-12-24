#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
int main() {

    const int N=200000;
    vector<ll>inv(N+1);
    inv[1]=1;
    for(int i=2;i<=N;++i) {
        inv[i]=mod-(mod/i)*inv[mod%i]%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<int>p(n,-1),sz(n,1);
        vector<ll>a(n),b(n);
        for(int i=1;i<n;++i) {
            scanf("%d",&p[i]);
            --p[i];
        }
        for(ll&x:a) {
            scanf("%lld",&x);
        }
        for(ll&x:b) {
            scanf("%lld",&x);
        }
        for(int i=n-1;i>0;--i) {
            int u=p[i];
            if(b[i]>a[u] || a[i]>b[u]) {
                sz[u]+=sz[i];
            }
        }
        ll ans=1;
        for(int i=0;i<n;++i) {
            ans=ans*(i+1)%mod*inv[sz[i]]%mod;
        }
        printf("%lld\n",ans);
    }
}
