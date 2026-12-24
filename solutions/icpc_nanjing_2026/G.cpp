#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(1LL<<62);
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll x,y;
        scanf("%d%lld%lld",&n,&x,&y);
        vector<int>a(n),b(n);
        for(int&v:a) {
            scanf("%d",&v);
        }
        for(int&v:b) {
            scanf("%d",&v);
        }
        if(x>=y) {
            ll ans=0;
            for(int i=0;i<n;++i) {
                if(a[i]!=b[i]) {
                    ans+=y;
                }
            }
            printf("%lld\n",ans);
            continue;
        }
        // P[l][r] generates the half-open interval [l,r) without old seeds.
        vector<vector<ll>>p(n+1,vector<ll>(n+1));
        for(int len=1;len<=n;++len) {
            for(int l=0;l+len<=n;++l) {
                int r=l+len;
                p[l][r]=y+p[l+1][r];
                for(int t=l+1;t<r;++t) {
                    if(b[t]==b[l]) {
                        p[l][r]=
                            min(p[l][r],p[l+1][t]+p[t][r]+x*(t-l));
                    }
                }
            }
        }
        vector<ll>prev(n+1),cur(n+1),best(n);
        for(int j=0;j<=n;++j) {
            prev[j]=p[0][j];
        }
        for(int i=0;i<n;++i) {
            cur[0]=0;
            fill(best.begin(),best.end(),INF);
            for(int r=0;r<n;++r) {
                cur[r+1]=prev[r+1];
                if(b[r]==a[i]) {
                    best[r]=prev[r]-x*min(i,r);
                    // Consecutive retained positions may skip other equal
                    // values, which can be overwritten and recreated later.
                    for(int l=0;l<r;++l) {
                        if(b[l]==a[i]) {
                            best[r]=min(best[r],best[l]+p[l+1][r]);
                        }
                    }
                    cur[r+1]=min(cur[r+1],best[r]+x*max(i,r));
                }
                for(int l=0;l<=r;++l) {
                    cur[r+1]=min(cur[r+1],cur[l]+p[l][r+1]);
                }
            }
            prev.swap(cur);
        }
        printf("%lld\n",prev[n]);
    }
}
