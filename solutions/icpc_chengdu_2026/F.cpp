#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef vector<int> poly;
const int N=1<<19,M=2e5+10,K=4e5+10,mod=998244353;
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
struct node{
    int ch[26],fa,len;
};
node e[M];
int n,tot,last,cnt[M],ord[M],fac[M],ifac[M],ans[M];
ll sum[M];
char s[M];
poly tr[K];
void extend(int c){
    int u=++tot,p=last;
    e[u].len=e[p].len+1;
    while(p && !e[p].ch[c]){
        e[p].ch[c]=u;
        p=e[p].fa;
    }
    if(!p)e[u].fa=1;
    else{
        int v=e[p].ch[c];
        if(e[v].len==e[p].len+1)e[u].fa=v;
        else{
            int w=++tot;
            e[w]=e[v];
            e[w].len=e[p].len+1;
            e[v].fa=e[u].fa=w;
            while(p && e[p].ch[c]==v){
                e[p].ch[c]=w;
                p=e[p].fa;
            }
        }
    }
    last=u;
}
poly prod(poly &a,int l,int r){
    if(l>r)return {1};
    if(l==r)return {1,(mod-a[l])%mod};
    int mid=(l+r)/2;
    poly f=mul(prod(a,l,mid),prod(a,mid+1,r));
    if((int)f.size()>n+1)f.resize(n+1);
    return f;
}
poly inv(poly &a,int n){
    poly b{qpow(a[0],mod-2)};
    for(int len=2;len/2<n;len<<=1){
        int m=min(len,n);
        poly f(a.begin(),a.begin()+min(m,(int)a.size()));
        poly c=mul(f,b);
        c.resize(m);
        for(int &x:c){
            x=(mod-x)%mod;
        }
        c[0]=(c[0]+2)%mod;
        b=mul(b,c);
        b.resize(m);
    }
    return b;
}
poly logder(poly &a){
    poly f(max(1,(int)a.size()-1));
    for(int i=1;i<(int)a.size();++i){
        f[i-1]=(ll)a[i]*i%mod;
    }
    f=mul(f,inv(a,n));
    f.resize(n);
    return f;
}
void build(int p,int l,int r){
    if(l==r){
        tr[p]={(mod-l)%mod,1};
        return;
    }
    int mid=(l+r)/2;
    build(p*2,l,mid);
    build(p*2+1,mid+1,r);
    tr[p]=mul(tr[p*2],tr[p*2+1]);
}
void solve(int p,int l,int r,poly a){
    if(l==r){
        ans[l+1]=(a[1]-(ll)l*a[0]%mod+mod)%mod;
        return;
    }
    int mid=(l+r)/2,L=mid-l+1,R=r-mid,len=r-l+1;
    poly left(a.begin(),a.begin()+L+1);
    reverse(a.begin(),a.end());
    poly f=mul(a,tr[p*2]),right(R+1);
    for(int i=0;i<=R;++i){
        right[i]=f[len-i];
    }
    solve(p*2,l,mid,left);
    solve(p*2+1,mid+1,r,right);
}
int main(){
    Init();
    fac[0]=1;
    for(int i=1;i<M;++i){
        fac[i]=(ll)fac[i-1]*i%mod;
    }
    ifac[M-1]=qpow(fac[M-1],mod-2);
    for(int i=M-1;i;--i){
        ifac[i-1]=(ll)ifac[i]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s",&n,s);
        memset(e,0,sizeof(node)*(tot+1));
        memset(cnt,0,sizeof(int)*(n+1));
        tot=last=1;
        reverse(s,s+n);
        for(int i=0;i<n;++i){
            extend(s[i]-'a');
        }
        for(int i=1;i<=tot;++i){
            ++cnt[e[i].len];
            sum[i]=e[i].len-e[e[i].fa].len;
        }
        for(int i=1;i<=n;++i){
            cnt[i]+=cnt[i-1];
        }
        for(int i=1;i<=tot;++i){
            ord[cnt[e[i].len]--]=i;
        }
        for(int i=tot;i>1;--i){
            int u=ord[i];
            sum[e[u].fa]+=sum[u];
        }
        poly x,y;
        for(int i=2;i<=tot;++i){
            int d=e[i].len-e[e[i].fa].len;
            int a=sum[i]%mod,b=(sum[i]-d)%mod;
            if(a)x.push_back(a);
            if(b)y.push_back(b);
        }
        poly a=prod(x,0,(int)x.size()-1);
        poly b=prod(y,0,(int)y.size()-1);
        a=logder(a);b=logder(b);
        poly P(n+1);
        for(int i=1;i<=n;++i){
            P[i]=(b[i-1]-a[i-1]+mod)%mod;
        }
        build(1,0,n-1);
        solve(1,0,n-1,P);
        for(int i=1;i<=n;++i){
            printf("%d%c",(int)((ll)ans[i]*ifac[i]%mod),i==n?'\n':' ');
        }
    }
    return 0;
}
