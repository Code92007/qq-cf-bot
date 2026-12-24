#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+5;
int n,w[N],head[N],to[N*2],nxt[N*2],cnt,fa[N],q[N];
ll dp[N],sum,ans;

void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=head[u];
    head[u]=cnt;
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&w[i]);
        sum+=w[i];
    }
    for(int i=1;i<n;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        add(u,v);add(v,u);
    }
    q[1]=1;
    int tail=1;
    for(int i=1;i<=tail;++i){
        int u=q[i];
        for(int j=head[u];j;j=nxt[j]){
            int v=to[j];
            if(v==fa[u])continue;
            fa[v]=u;
            q[++tail]=v;
        }
    }
    for(int i=n;i>=1;--i){
        int u=q[i];
        ll s=0,mx=0;
        for(int j=head[u];j;j=nxt[j]){
            int v=to[j];
            if(v==fa[u])continue;
            s+=dp[v];
            mx=max(mx,dp[v]);
        }
        dp[u]=max(s,(ll)w[u]);
        ans=max(ans,max(s,mx+w[u]));
    }
    printf("%lld\n",sum-ans);
    return 0;
}
