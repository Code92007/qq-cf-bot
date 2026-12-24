#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);

        vector<ll>a(n+1);
        ll sum=0;
        for(int i=1;i<=n;++i) {
            scanf("%lld",&a[i]);
            sum+=a[i];
        }

        vector<int>order(n);
        iota(order.begin(),order.end(),1);
        sort(order.begin(),order.end(),[&](int x,int y) {
            if(a[x]!=a[y]) {
                return a[x]<a[y];
            }
            return x<y;
        });

        ll ans=sum-a[order[n-1]]-a[order[n-2]];
        printf("%lld\n",ans);

        vector<int>pre(n+1),nxt(n+1);
        for(int i=1;i<=n;++i) {
            pre[i]=(i==1?n:i-1);
            nxt[i]=(i==n?1:i+1);
        }

        for(int k=0;k<n-3;++k) {
            int v=order[k];
            int l=pre[v];
            int r=nxt[v];

            printf("%d %d %d\n",l,v,r);
            nxt[l]=r;
            pre[r]=l;
        }

        int x=order[n-3];
        int y=nxt[x];
        int z=nxt[y];
        printf("%d %d %d\n",x,y,z);
    }

    return 0;
}
