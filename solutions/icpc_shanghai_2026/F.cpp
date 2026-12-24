#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
const int N=1e6+5;
char s[N];
int a[2*N],pi[N];

int power(int a,int b){
    int r=1;
    while(b){
        if(b&1) r=(ll)r*a%mod;
        a=(ll)a*a%mod;
        b>>=1;
    }
    return r;
}

void dft(vector<int>& f,const vector<int>& w){
    int n=f.size();
    for(int i=1,j=0;i<n;i++){
        int k=n>>1;
        while(j&k){
            j^=k;
            k>>=1;
        }
        j^=k;
        if(i<j) swap(f[i],f[j]);
    }
    for(int k=1;k<n;k<<=1){
        for(int i=0;i<n;i+=2*k){
            for(int j=0;j<k;j++){
                int u=f[i+j],v=(ll)f[i+j+k]*w[k+j]%mod;
                f[i+j]=u+v<mod?u+v:u+v-mod;
                f[i+j+k]=u>=v?u-v:u-v+mod;
            }
        }
    }
}

int main(){
    int n,d=0;
    scanf("%d%s",&n,s);
    for(int i=0;i<n;i++){
        if(s[i]=='R') ++d;
        else if(s[i]=='L') --d;
        else a[N+d]^=1;
    }
    int l=-n,r=n;
    while(l<=r && !a[N+l]) l++;
    if(l>r){
        puts("1");
        return 0;
    }
    while(!a[N+r]) r--;
    int w=r-l+1+n,lim=1;
    while(lim<w+n) lim<<=1;
    vector<int> h(lim),sum(w+1),root(lim);
    for(int i=0;i<w;i++){
        h[i]=(i<=r-l?a[N+l+i]:0)^(i>=d?h[i-d]:0);
        sum[i+1]=sum[i]+h[i];
    }
    int start=r-l;
    for(int i=1,j=0;i<d;i++){
        while(j && h[start+i]!=h[start+j]) j=pi[j-1];
        if(h[start+i]==h[start+j]) j++;
        pi[i]=j;
    }
    int t=d-pi[d-1];
    if(d%t) t=d;
    int extra=2*(max(0,-l)+max(0,r-d)),ans=n;
    if(t>=n-extra){
        printf("%d\n",ans);
        return 0;
    }
    for(int k=1;k<lim;k<<=1){
        root[k]=1;
        int step=power(3,(mod-1)/(2*k));
        for(int j=1;j<k;j++){
            root[k+j]=(ll)root[k+j-1]*step%mod;
        }
    }
    dft(h,root);
    for(int i=0;i<=lim/2;i++){
        int j=(lim-i)%lim;
        h[i]=h[j]=(ll)h[i]*h[j]%mod;
    }
    dft(h,root);
    int inv=power(lim,mod-2);
    for(int k=t;k+extra<ans;k+=t){
        int both=(ll)h[k]*inv%mod;
        int lights=sum[w]+sum[w-k]-2*both;
        ans=min(ans,extra+k+lights);
    }
    printf("%d\n",ans);
    return 0;
}
