#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=2e5+5,K=18;
int n,tot,dep[N],ch[N][3],pos[N],path[N],kind[N],spf[N];
int up[K][N],f[K][N],g[K][N],cnt[2*N];
char s[N];
struct Item{
    int x,y,id;
};

void ranks(){
    int mx=3;
    for(int k=1;(1<<k)<=n;k++){
        vector<Item> a;
        for(int v=1;v<=tot;v++){
            int u=up[k-1][v];
            up[k][v]=up[k-1][u];
            if(dep[v]<(1<<k)) continue;
            a.push_back({f[k-1][u],f[k-1][v],v});
            a.push_back({g[k-1][v],g[k-1][u],-v});
        }
        if(a.empty()) break;
        vector<Item> b(a.size());
        for(int pass=0;pass<2;pass++){
            fill(cnt,cnt+mx+1,0);
            for(auto t:a) cnt[pass?t.x:t.y]++;
            for(int i=1;i<=mx;i++) cnt[i]+=cnt[i-1];
            for(int i=(int)a.size()-1;i>=0;i--){
                Item t=a[i];
                b[--cnt[pass?t.x:t.y]]=t;
            }
            a.swap(b);
        }
        P last(-1,-1);
        mx=0;
        for(auto t:a){
            P key(t.x,t.y);
            if(key!=last) ++mx;
            if(t.id>0) f[k][t.id]=mx;
            else g[k][-t.id]=mx;
            last=key;
        }
    }
}

bool equalpart(int a,int b,int len){
    int k=31-__builtin_clz(len),z=1<<k;
    return f[k][path[a+z]]==f[k][path[b+z]] && f[k][path[a+len]]==f[k][path[b+len]];
}

map<array<int,4>,int> ids;
int label(int m){
    int l=0;
    for(int k=K-1;k>=0;k--){
        int z=1<<k;
        if(2*(l+z)<m && f[k][path[l+z]]==g[k][path[m-l]]) l+=z;
    }
    int len=m-2*l,d=len;
    for(int x=len;x>1;){
        int p=spf[x];
        while(x%p==0) x/=p;
        while(d%p==0 && equalpart(l,l+d/p,len-d/p)) d/=p;
    }
    int k=31-__builtin_clz(d),z=1<<k;
    P a(f[k][path[l+z]],f[k][path[l+d]]);
    P b(g[k][path[l+d]],g[k][path[l+z]]);
    a=min(a,b);
    array<int,4> key={path[l],d,a.first,a.second};
    return ids.emplace(key,ids.size()+1).first->second;
}

set<int> cuts;
multiset<int> gaps;

void insertcut(int i){
    auto it=cuts.lower_bound(i);
    int r=*it,l=*prev(it);
    gaps.erase(gaps.find(r-l));
    gaps.insert(i-l);
    gaps.insert(r-i);
    cuts.insert(it,i);
}

void erasecut(int i){
    auto it=cuts.find(i);
    int l=*prev(it),r=*next(it);
    gaps.erase(gaps.find(i-l));
    gaps.erase(gaps.find(r-i));
    gaps.insert(r-l);
    cuts.erase(it);
}

int main(){
    scanf("%d%s",&n,s+1);
    for(int i=1;i<=n;i++){
        int c=s[i]=='R'?0:(s[i]=='G'?1:2),v=pos[i-1];
        if(v && f[0][v]==c+1) pos[i]=up[0][v];
        else{
            if(!ch[v][c]){
                int u=ch[v][c]=++tot;
                up[0][u]=v; dep[u]=dep[v]+1;
                f[0][u]=g[0][u]=c+1;
            }
            pos[i]=ch[v][c];
        }
    }
    ranks();
    for(int i=2;i<=n;i++){
        if(spf[i]) continue;
        for(int j=i;j<=n;j+=i){
            if(!spf[j]) spf[j]=i;
        }
    }
    for(int i=1;i<=n;i++){
        int v=pos[i];
        path[dep[v]]=v;
        if(v && !kind[v]) kind[v]=label(dep[v]);
    }
    vector<vector<int>> groups(ids.size()+1);
    cuts.insert(0);cuts.insert(n);gaps.insert(n);
    for(int i=1;i<n;i++){
        if(pos[i]) groups[kind[pos[i]]].push_back(i);
        else insertcut(i);
    }
    int ans=n,last=kind[pos[n]];
    for(int j=1;j<(int)groups.size();j++){
        if(last && j!=last) continue;
        for(int i:groups[j]) insertcut(i);
        ans=min(ans,*gaps.rbegin());
        for(int i:groups[j]) erasecut(i);
    }
    printf("%d\n",ans);
    return 0;
}
