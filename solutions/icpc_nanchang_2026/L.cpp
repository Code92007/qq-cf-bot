#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int B=18,N=1<<B,M=1<<(B/2);
int n,q,a[N],p[B+1],b[B],v[M];
ll ans[N],f[N];

void add(int d,int w){
    if(!w)return;
    int len=1;
    for(int j=0;j<B;++j){
        int x=0;
        if(d<=B/2)x=b[j];
        else if(!b[j]){
            x=1<<j;
            for(int k=j+1;k<B;++k){
                if(__builtin_parity(b[k]&x))x|=1<<k;
            }
        }
        if(!x)continue;
        for(int k=0;k<len;++k){
            v[len+k]=v[k]^x;
        }
        len*=2;
    }
    if(d<=B/2){
        for(int i=0;i<len;++i){
            ans[v[i]]+=w;
        }
    }
    else{
        ll z=1ll*w*(1<<d);
        for(int i=0;i<len;++i){
            f[v[i]]+=z;
        }
    }
}

int main(){
    scanf("%d%d",&n,&q);
    int cnt=0;
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        memset(b,0,sizeof b);
        int d=0,last=i;
        for(int j=cnt;j>=1;--j){
            p[j]=p[j-1];
        }
        p[0]=i;
        for(int j=0;j<=cnt;++j){
            int k=p[j],x=a[k];
            while(x){
                int t=31-__builtin_clz(x);
                if(!b[t]){
                    add(d,last-k);
                    b[t]=x;
                    last=k;
                    p[d++]=k;
                    break;
                }
                x^=b[t];
            }
        }
        add(d,last);
        cnt=d;
    }
    for(int d=1;d<N;d*=2){
        for(int i=0;i<N;i+=2*d){
            for(int j=i;j<i+d;++j){
                ll x=f[j],y=f[j+d];
                f[j]=x+y;
                f[j+d]=x-y;
            }
        }
    }
    while(q--){
        int x;
        scanf("%d",&x);
        printf("%lld\n",ans[x]+f[x]/N);
    }
    return 0;
}
