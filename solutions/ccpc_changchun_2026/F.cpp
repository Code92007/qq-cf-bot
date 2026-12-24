#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1000000007;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<int>a(n);
        for(int&x:a) {
            scanf("%d",&x);
        }
        vector<vector<int>>choose(n+1,vector<int>(n+1));
        for(int i=0;i<=n;++i) {
            choose[i][0]=choose[i][i]=1;
            for(int j=1;j<i;++j) {
                choose[i][j]=(choose[i-1][j-1]+choose[i-1][j])%mod;
            }
        }
        vector<vector<vector<int>>>f(n,vector<vector<int>>(n));
        vector<vector<int>>u(n,vector<int>(n));
        auto get=[&](int l,int r,int t) -> ll {
            if(t<0) {
                return 0;
            }
            if(l>r) {
                return 1;
            }
            return f[l][r][min(t,r-l+1)];
        };
        auto ways=[&](int l,int r) -> ll {
            if(l>r) {
                return 1;
            }
            if(l==0 || r==n-1) {
                return u[l][r];
            }
            return f[l][r].back();
        };
        for(int len=1;len<=n;++len) {
            for(int l=0;l+len<=n;++l) {
                int r=l+len-1;
                f[l][r].assign(len+1,0);
                for(int t=1;t<=len;++t) {
                    ll add=0;
                    for(int x=l;x<=r;++x) {
                        if(a[x]==-1 || a[x]==t) {
                            ll product=
                                (get(l,x-1,t-1)*get(x+1,r,t-1)-
                                 get(l,x-1,t-2)*get(x+1,r,t-2))%
                                mod;
                            add=(add+product*choose[len-1][x-l])%mod;
                        }
                    }
                    f[l][r][t]=(f[l][r][t-1]+add+mod)%mod;
                }
                if(l==0 || r==n-1) {
                    ll sum=0;
                    for(int x=l;x<=r;++x) {
                        if(a[x]==-1 || a[x]==0) {
                            sum=(sum+ways(l,x-1)*ways(x+1,r)%mod*
                                            choose[len-1][x-l])%
                                 mod;
                        }
                    }
                    u[l][r]=sum;
                }
            }
        }
        printf("%d\n",u[0][n-1]);
    }
}
