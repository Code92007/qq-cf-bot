#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef vector<int> poly;
const int N=1<<19,M=2e5+10,mod=998244353;
int qpow(int a,ll n){
    int res=1;
    for(;n;n>>=1,a=(ll)a*a%mod){
        if(n&1)res=(ll)res*a%mod;
    }
    return res;
}
int size(int x){
    int n=1;
    while(n<x){
        n<<=1;
    }
    return n;
}
namespace Poly{
    int w[N];
    ull F[N];
    void Init(){
        for(int i=1;i<N;i<<=1){
            w[i]=1;
            int t=qpow(3,(mod-1)/i/2);
            for(int j=1;j<i;++j){
                w[i+j]=(ll)w[i+j-1]*t%mod;
            }
        }
    }
    int Mod(int x){
        return x<mod?x:x-mod;
    }
    void DFT(poly &f,int n){
        f.resize(n);
        for(int i=0,j=0;i<n;++i){
            F[i]=f[j];
            for(int k=n>>1;(j^=k)<k;k>>=1){
            }
        }
        if(n<=4){
            for(int i=1;i<n;i<<=1){
                for(int j=0;j<n;j+=i<<1){
                    for(int k=0;k<i;++k){
                        ull t=F[j+k+i]*w[i+k]%mod;
                        F[j+k+i]=F[j+k]+mod-t;
                        F[j+k]+=t;
                    }
                }
            }
        }
        else{
            for(int j=0;j<n;j+=2){
                int t=F[j+1];
                F[j+1]=Mod(F[j]+mod-t);
                F[j]=Mod(F[j]+t);
            }
            for(int j=0;j<n;j+=4){
                int x=F[j+2],y=F[j+3]*w[3]%mod;
                F[j+2]=F[j]+mod-x;F[j]+=x;
                F[j+3]=F[j+1]+mod-y;F[j+1]+=y;
            }
            for(int i=4;i<n;i<<=1){
                for(int j=0;j<n;j+=i<<1){
                    int *W=w+i;
                    ull *a=F+j,*b=F+j+i;
                    for(int k=0;k<i;k+=4,W+=4,a+=4,b+=4){
                        int t0=(ull)W[0]*b[0]%mod;
                        int t1=(ull)W[1]*b[1]%mod;
                        int t2=(ull)W[2]*b[2]%mod;
                        int t3=(ull)W[3]*b[3]%mod;
                        b[0]=a[0]+mod-t0;a[0]+=t0;
                        b[1]=a[1]+mod-t1;a[1]+=t1;
                        b[2]=a[2]+mod-t2;a[2]+=t2;
                        b[3]=a[3]+mod-t3;a[3]+=t3;
                    }
                }
            }
        }
        for(int i=0;i<n;++i){
            f[i]=F[i]%mod;
        }
    }
    void IDFT(poly &f,int n){
        f.resize(n);
        reverse(f.begin()+1,f.end());
        DFT(f,n);
        int v=qpow(n,mod-2);
        for(int &x:f){
            x=(ll)x*v%mod;
        }
    }
}
using namespace Poly;
poly mul(poly a,poly b){
    if(a.empty() || b.empty())return {};
    int len=a.size()+b.size()-1;
    if(min(a.size(),b.size())<=32){
        poly c(len);
        for(int i=0;i<(int)a.size();++i){
            for(int j=0;j<(int)b.size();++j){
                c[i+j]=(c[i+j]+(ll)a[i]*b[j])%mod;
            }
        }
        return c;
    }
    int n=size(len);
    a.resize(n);b.resize(n);
    DFT(a,a.size());DFT(b,b.size());
    for(int i=0;i<n;++i){
        a[i]=(ll)a[i]*b[i]%mod;
    }
    IDFT(a,a.size());
    a.resize(len);
    return a;
}
int n,st,fac[M],f[3][M],sum[4][M];
char a[M],b[M],c[M];
int take(char c){
    if(c=='1')return 1;
    if(c=='0')return -1;
    return 0;
}
int norm(ll x){
    x%=mod;
    if(x<0)x+=mod;
    return x;
}
void calc(int i){
    int x=take(a[i]),y=take(c[i]);
    int A=x*(c[i]!='1'),B=y*(a[i]!='1'),C=x*y;
    f[0][i]=norm((ll)A*sum[0][i]);
    f[1][i]=norm((ll)(A+B+C)*sum[2][i]+2ll*(B+C)*sum[0][i]);
    f[2][i]=norm((ll)B*sum[3][i]+(ll)(A+C)*sum[2][i]
                +2ll*C*sum[0][i]+(ll)B*sum[1][i]);
}
void update(int l,int mid,int r){
    poly x,y,z;
    bool fx=false,fy=false,fz=false;
    for(int i=l;i<=mid;++i){
        x.push_back(f[0][i]);y.push_back(f[1][i]);z.push_back(f[2][i]);
        fx|=f[0][i]!=0;fy|=f[1][i]!=0;fz|=f[2][i]!=0;
    }
    poly a(r-l+1),b(r-l+1),c(r-l+1);
    for(int i=0;i<=r-l;++i){
        a[i]=fac[i];b[i]=fac[i+1];c[i]=fac[i+2];
    }
    if(fx){
        poly u=mul(x,b),v=mul(x,c);
        for(int i=mid+1;i<=r;++i){
            sum[0][i]=(sum[0][i]+u[i-l])%mod;
            sum[1][i]=(sum[1][i]+v[i-l])%mod;
        }
    }
    if(fy){
        poly u=mul(y,a);
        for(int i=mid+1;i<=r;++i){
            sum[2][i]=(sum[2][i]+u[i-l])%mod;
        }
    }
    if(fz){
        poly u=mul(z,b);
        for(int i=mid+1;i<=r;++i){
            sum[3][i]=(sum[3][i]+u[i-l])%mod;
        }
    }
}
void cdq(int l,int r){
    if(r-l<=48){
        for(int i=l;i<=r;++i){
            if(i!=st)calc(i);
            for(int j=i+1;j<=r;++j){
                int d=j-i;
                sum[0][j]=(sum[0][j]+(ll)f[0][i]*fac[d+1])%mod;
                sum[1][j]=(sum[1][j]+(ll)f[0][i]*fac[d+2])%mod;
                sum[2][j]=(sum[2][j]+(ll)f[1][i]*fac[d])%mod;
                sum[3][j]=(sum[3][j]+(ll)f[2][i]*fac[d+1])%mod;
            }
        }
        return;
    }
    int mid=(l+r)/2;
    cdq(l,mid);
    update(l,mid,r);
    cdq(mid+1,r);
}
int solve(){
    if(a[1]=='0' || a[n]=='0' || b[1]=='0' || b[n]=='0')return 0;
    for(int i=1;i<n;++i){
        c[i]=b[i+1];
    }
    a[1]=c[n-1]='1';
    for(int i=0;i<3;++i){
        memset(f[i],0,sizeof(int)*n);
    }
    for(int i=0;i<4;++i){
        memset(sum[i],0,sizeof(int)*n);
    }
    f[0][1]=(c[1]!='1');
    f[1][1]=f[2][1]=norm(2ll*take(c[1]));
    st=1;
    for(int i=2;i<n;++i){
        if(a[i]=='1' || c[i]=='1'){
            cdq(st,i);
            st=i;
        }
    }
    return f[2][n-1];
}
int main(){
    Init();
    fac[0]=1;
    for(int i=1;i<M;++i){
        fac[i]=(ll)fac[i-1]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s%s",&n,a+1,b+1);
        printf("%d\n",solve());
    }
    return 0;
}
