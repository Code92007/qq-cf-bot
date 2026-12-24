#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        ll x,y,z;
        scanf("%d%d%lld%lld%lld",&n,&m,&x,&y,&z);
        vector<ll>a(n+1),b(m+1);
        for(int i=1;i<=n;++i) {
            scanf("%lld",&a[i]);
        }
        for(int j=1;j<=m;++j) {
            scanf("%lld",&b[j]);
        }
        vector<ll>dp(n+1),ndp(n+1);
        for(int i=0;i<=n;++i) {
            dp[i]=x+i*z;
        }
        const ll INF=4000000000000000000LL;
        for(int j=1;j<=m;++j) {
            ll begin=INF;
            for(int i=0;i<=n;++i) {
                begin=min(begin,dp[i]+(n-i)*z+x);
            }
            ndp[0]=INF;
            for(int i=1;i<=n;++i) {
                ll cost=llabs(a[i]-b[j])*y;
                ndp[i]=min({ndp[i-1]+z,dp[i-1]+cost,
                             begin+(i-1)*z+cost});
            }
            dp.swap(ndp);
        }
        ll ans=INF;
        for(int i=0;i<=n;++i) {
            ans=min(ans,dp[i]+(n-i)*z);
        }
        printf("%lld\n",ans);
    }
}
