#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=505,mod=998244353;
int p[N],pos[N],s[N][N],f[2][N][N];

void add(int &x,int y) {
    x+=y;
    if (x>=mod) x-=mod;
}

int main() {
    int T;
    if (scanf("%d",&T)!=1) return 0;
    while (T--) {
        int n,m=0,ed=0;
        scanf("%d",&n);
        for (int i=1,x;i<=n;i++) {
            scanf("%d",&x);
            if (x!=n) p[x]=++m,pos[m]=x;
            else ed=i;
        }
        if (ed==n) {
            puts("0");
            continue;
        }
        for (int a=1;a<=m;a++) {
            for (int r=1;r<=m;r++) {
                s[a][r]=s[a-1][r]+(p[a]<=r);
            }
        }
        memset(f,0,sizeof f);
        f[0][0][0]=1;
        for (int b=0;b<m;b++) {
            auto &g=f[b&1];
            auto &h=f[(b+1)&1];
            memset(h,0,sizeof h);
            for (int a=b;a<=m && a<=2*b;a++) {
                int sum=0,u=a<m?p[a+1]:0,v=a+1<m?p[a+2]:0;
                for (int r=0;r<=m;r++) {
                    if (r && pos[r]<=a && sum) {
                        add(h[a][r],(ll)sum*(a-b)%mod);
                        if (u) add(h[a+1][r],sum);
                    }
                    if (u && r==u) add(h[a+1][r],(ll)sum*(a-b+1)%mod);
                    if (v && r==v) add(h[a+2][r],sum);
                    int x=g[a][r];
                    if (x) {
                        add(h[a][r],(ll)x*(s[a][r]-b)%mod);
                        if (u && u<=r) add(h[a+1][r],x);
                        add(sum,x);
                    }
                }
            }
        }
        printf("%d\n",f[m&1][m][m]);
    }
    return 0;
}
