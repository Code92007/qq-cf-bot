#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=1e6+5;
int n,a[N],h[N],w[N],id[N],ord[N],lev[N],s[N],fa[N];
bool core[N];
P job[N];

int find(int x){
    int r=x;
    while(r!=fa[r]){
        r=fa[r];
    }
    while(x!=r){
        int y=fa[x];
        fa[x]=r;
        x=y;
    }
    return r;
}

void sol(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d%d%d",&a[i],&h[i],&w[i]);
        id[i]=ord[i]=i;
    }
    sort(id+1,id+n+1,[&](int i,int j){return h[i]>h[j];});
    sort(ord+1,ord+n+1,[&](int i,int j){return a[i]>a[j];});
    int p=1,mx=-1,m=0;
    ll sum=0;
    for(int j=1;j<=n;++j){
        int i=ord[j];
        while(p<=n && h[id[p]]>a[i]){
            mx=max(mx,a[id[p]]);
            ++p;
        }
        core[i]=mx<h[i];
        if(core[i]){
            lev[m++]=h[i];
            sum+=w[i];
        }
    }
    sort(lev,lev+m);
    m=unique(lev,lev+m)-lev;
    for(int i=1;i<=n;++i){
        if(!core[i])continue;
        int y=upper_bound(lev,lev+m,h[i])-lev;
        int x=upper_bound(lev,lev+m,a[i])-lev;
        s[i]=x-y;
        id[y]=s[i];
    }
    for(int i=1;i<=n;++i){
        if(core[i])continue;
        int x=upper_bound(lev,lev+m,a[i])-lev;
        s[i]=x?-id[x]:-id[1]-1;
        w[i]=0;
    }
    for(int i=1;i<=n;++i){
        ord[i]=i;
    }
    sort(ord+1,ord+n+1,[&](int i,int j){
        if(abs(s[i])!=abs(s[j]))return abs(s[i])>abs(s[j]);
        return s[i]>s[j];
    });
    int k=0;
    ll base=0;
    for(int j=1;j<=n;++j){
        int i=ord[j];
        if(s[i]>=0){
            ++k;
            base+=w[i];
            job[j]={-w[i],k};
        }
        else job[j]={w[i],k};
    }
    sort(job+1,job+n+1,greater<P>());
    for(int j=0;j<=k;++j){
        fa[j]=j;
    }
    ll best=0,val=base;
    if(!(k&1))best=val;
    int used=0;
    for(int j=1;j<=n;++j){
        int slot=find(job[j].second);
        if(!slot)continue;
        fa[slot]=find(slot-1);
        val+=job[j].first;
        ++used;
        if((used&1)==(k&1))best=max(best,val);
    }
    printf("%lld\n",sum-best);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
