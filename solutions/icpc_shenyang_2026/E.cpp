#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

static constexpr int mod=998244353;
static constexpr int mi=3001;

int main() {

    vector<int>inv(mi+1);
    inv[1]=1;
    for(int i=2;i<=mi;++i) {
        inv[i]=mod-static_cast<int>(1LL*(mod/i)*inv[mod%i]%mod);
    }

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<int>a(n+1);
        vector<int>suf(n+2,0);
        for(int i=1;i<=n;++i) {
            scanf("%d",&a[i]);
        }
        for(int i=n;i>=1;--i) {
            suf[i]=suf[i+1]+a[i];
        }

        vector<int>ans(n+1);

        const int fl=1+suf[2];
        vector<int>pre(fl+1,0);
        int v=a[1]-2;
        if(v<0) {
            v+=mod;
        }
        int ipot=1;

        for(int k=1;k<=fl;++k) {
            ipot=static_cast<int>(1LL*ipot*inv[2]%mod);
            int cor=static_cast<int>(1LL*v*ipot%mod);
            int val=a[1]+2*k-2-cor;
            if(val<0) {
                val+=mod;
            }
            pre[k]=val;
        }
        ans[1]=pre[1];

        for(int i=2;i<=n;++i) {
            const int ib=a[i];
            const int limit=1+suf[i+1];
            const int mr=ib+limit-1;

            vector<int>g(mr+1);
            for(int m=0;m<=mr;++m) {
                int val=pre[m+1]+m;
                if(val>=mod) {
                    val-=mod;
                }
                g[m]=val;
            }

            vector<int>pro(mr+1,0);
            const int ip=inv[ib+1];
            for(int r=0;r<=ib;++r) {
                pro[r]=ip;
            }

            vector<int>now(limit+1,0);
            ll is=0;
            for(int m=0;m<=ib;++m) {
                is+=g[m];
            }
            int fv=static_cast<int>((is%mod)*ip%mod)+1;
            if(fv>=mod) {
                fv-=mod;
            }
            now[1]=fv;

            for(int k=2;k<=limit;++k) {
                const int top=ib+k-1;
                int ps=0;
                unsigned __int128 dp=0;

                // Descending order preserves the old probability[r - 1].
                for(int r=top;r>=1;--r) {
                    int term=
                        static_cast<int>(1LL*pro[r-1]*inv[r+1]%mod);
                    ps+=term;
                    if(ps>=mod) {
                        ps-=mod;
                    }
                    pro[r]=ps;

                    dp+=static_cast<ull>(ps)*g[top-r];
                }

                pro[0]=ps;
                dp+=static_cast<ull>(ps)*g[top];

                int val=static_cast<int>(dp%mod)+k;
                if(val>=mod) {
                    val-=mod;
                }
                now[k]=val;
            }

            ans[i]=now[1];
            pre.swap(now);
        }

        for(int i=1;i<=n;++i) {
            if(i>1) {
                printf(" ");
            }
            printf("%d",ans[i]);
        }
        printf("\n");
    }
    return 0;
}
