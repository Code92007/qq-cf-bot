#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N=1e6+5;
int n,p[N],c[N],pos[N],who[N],head[N],nxt[2*N],to[2*N],num[2*N],edges;
int fa[N],sz[N],best[N],extra[N],stk[N];
bool vis[N];

int find(int x){
    while(x!=fa[x]){
        fa[x]=fa[fa[x]];
        x=fa[x];
    }
    return x;
}

void add(int u,int v,int id){
    to[++edges]=v;
    num[edges]=id;
    nxt[edges]=head[u];
    head[u]=edges;
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        scanf("%d",&p[i]);
    }
    for(int i=1;i<=n;i++){
        scanf("%d",&c[i]);
        fa[i]=best[i]=i;
        sz[i]=1;
    }
    int cnt=0;
    for(int i=2;i<=n;i++){
        for(int j=i;j>1&&p[j-1]>p[j];j--){
            int u=p[j-1],v=p[j],a=find(u),b=find(v);
            if(++cnt>n || (a==b && extra[a]) || (a!=b && extra[a] && extra[b])){
                puts("-1");
                return 0;
            }
            pos[cnt]=j-1;
            swap(p[j-1],p[j]);
            if(a==b){
                extra[a]=u;
                who[cnt]=u;
            }
            else{
                add(u,v,cnt);
                add(v,u,cnt);
                if(sz[a]<sz[b]) swap(a,b);
                sz[a]+=sz[b];
                fa[b]=a;
                if(c[best[a]]<c[best[b]]) best[a]=best[b];
                if(extra[b]) extra[a]=extra[b];
            }
        }
    }
    for(int i=1;i<=n;i++){
        if(i!=fa[i]) continue;
        int root=extra[i]?extra[i]:best[i];
        int top=0;
        vis[root]=true;
        stk[++top]=root;
        while(top){
            int u=stk[top--];
            for(int e=head[u];e;e=nxt[e]){
                int v=to[e];
                if(vis[v]) continue;
                vis[v]=true;
                who[num[e]]=v;
                stk[++top]=v;
            }
        }
    }
    ll ans=0;
    for(int i=1;i<=cnt;i++){
        ans+=c[who[i]];
    }
    printf("%lld\n%d\n",ans,cnt);
    for(int i=1;i<=cnt;i++){
        printf("%d %d\n",pos[i],who[i]);
    }
    return 0;
}
