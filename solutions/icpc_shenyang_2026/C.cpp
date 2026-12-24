#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);

    const ll INF=(1LL<<62);

    while(T--) {
        int n,m;
        ll A,B,C;
        scanf("%d%d%lld%lld%lld",&n,&m,&A,&B,&C);

        if(A<=B) {
            for(int i=0;i<n;++i) {
                int address;
                scanf("%d",&address);
            }
            printf("%lld\n",1LL*n*A);
            continue;
        }

        const int width=m+1;
        vector<ll>dp(width*width,INF);
        vector<ll>rm(width,INF);

        dp[0]=0;
        rm[0]=0;

        const ll hd=B-A;
        const ll md=C-A;

        for(int i=0;i<n;++i) {
            int z;
            scanf("%d",&z);

            const int base=z*width;
            ll nrm=INF;

            for(int x=0;x<=m;++x) {
                if(x==z) {
                    continue;
                }

                ll hc=min(dp[base+x],dp[x*width+z]);
                if(hc!=INF) {
                    hc+=hd;
                }

                ll mc=INF;
                if(rm[x]!=INF) {
                    mc=rm[x]+md;
                }

                const ll val=min(hc,mc);
                dp[base+x]=val;
                nrm=min(nrm,val);
            }

            rm[z]=nrm;
        }

        const ll best=*min_element(rm.begin(),rm.end());
        printf("%lld\n",1LL*n*A+best);
    }

    return 0;
}
