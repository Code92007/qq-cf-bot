#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e7+10,M=305,mod=1e9+7;
int p,a,r,d,k,g,id[N],h[N],pw[M],tr[M][M];
int f[M],v[M],seq[M*2],c[M*2],b[M*2],tmp[M*2];
int rec[M],ans[M],base[M];
char s[M];
int qpow(int x,int y,int m){
    int res=1;
    while(y){
        if(y&1)res=(ll)res*x%m;
        x=(ll)x*x%m;
        y>>=1;
    }
    return res;
}
int root(){
    vector<int> fac;
    int x=p-1;
    for(int i=2;i*i<=x;++i){
        if(x%i)continue;
        fac.push_back(i);
        while(x%i==0){
            x/=i;
        }
    }
    if(x>1)fac.push_back(x);
    for(int z=2;;++z){
        bool ok=true;
        for(int &v:fac){
            if(qpow(z,(p-1)/v,p)==1)ok=false;
        }
        if(ok)return z;
    }
}
void bm(int n){
    c[0]=b[0]=1;
    int len=0,last=1,step=1;
    for(int i=0;i<n;++i){
        int delta=seq[i];
        for(int j=1;j<=len;++j){
            delta=(delta+(ll)c[j]*seq[i-j])%mod;
        }
        if(!delta){
            ++step;
            continue;
        }
        memcpy(tmp,c,sizeof c);
        int w=(ll)delta*qpow(last,mod-2,mod)%mod;
        for(int j=0;j+step<n;++j){
            c[j+step]=(c[j+step]-(ll)w*b[j]%mod+mod)%mod;
        }
        if(2*len<=i){
            len=i+1-len;
            memcpy(b,tmp,sizeof b);
            last=delta;
            step=1;
        }
        else ++step;
    }
    k=len;
    for(int i=0;i<k;++i){
        rec[i]=(mod-c[i+1])%mod;
    }
}
void mul(int *x,int *y){
    memset(tmp,0,sizeof tmp);
    for(int i=0;i<k;++i){
        if(!x[i])continue;
        for(int j=0;j<k;++j){
            tmp[i+j]=(tmp[i+j]+(ll)x[i]*y[j])%mod;
        }
    }
    for(int i=2*k-2;i>=k;--i){
        if(!tmp[i])continue;
        for(int j=0;j<k;++j){
            tmp[i-1-j]=(tmp[i-1-j]+(ll)tmp[i]*rec[j])%mod;
        }
    }
    memcpy(x,tmp,sizeof(int)*k);
}
int main(){
    scanf("%d%d%d%s",&p,&a,&r,s);
    d=gcd(a,p-1);
    g=(p==2?1:root());
    int w=qpow(g,d,p),m=(p-1)/d;
    pw[0]=1;
    for(int i=1;i<d;++i){
        pw[i]=(ll)pw[i-1]*g%p;
    }
    h[0]=1;
    for(int i=1;i<m;++i){
        h[i]=(ll)h[i-1]*w%p;
    }
    for(int i=0;i<d;++i){
        int x=pw[i];
        for(int j=0;j<m;++j){
            id[x]=i+1;
            x=(ll)x*w%p;
        }
    }
    tr[0][0]=1;
    tr[0][id[p-1]]=p-1;
    for(int i=0;i<d;++i){
        tr[i+1][i+1]=1;
        for(int j=0;j<m;++j){
            int x=pw[i]-h[j];
            if(x<0)x+=p;
            tr[i+1][id[x]]+=d;
        }
    }
    f[0]=1;
    int t=id[r],n=2*(d+1);
    for(int z=0;z<n;++z){
        seq[z]=f[t];
        memset(v,0,sizeof v);
        for(int i=0;i<=d;++i){
            for(int j=0;j<=d;++j){
                v[i]=(v[i]+(ll)tr[i][j]*f[j])%mod;
            }
        }
        memcpy(f,v,sizeof f);
    }
    bm(n);
    ans[0]=1;
    if(k==1)base[0]=rec[0];
    else base[1]=1;
    vector<int> bits;
    int len=strlen(s);
    while(len){
        int carry=0;
        for(int i=0;i<len;++i){
            int x=carry*10+s[i]-'0';
            s[i]='0'+x/2;
            carry=x%2;
        }
        bits.push_back(carry);
        int z=0;
        while(z<len && s[z]=='0'){
            ++z;
        }
        memmove(s,s+z,len-z);
        len-=z;
    }
    for(int &x:bits){
        if(x)mul(ans,base);
        mul(base,base);
    }
    int res=0;
    for(int i=0;i<k;++i){
        res=(res+(ll)ans[i]*seq[i])%mod;
    }
    printf("%d\n",res);
    return 0;
}
