#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+5;
int n,m,k,u[N],v[N],w[N],pre[N],q[N],a[N],id[N];
bool ban[N],vis[N];
vector<int> g[N];

void sol(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i){
        g[i].clear();
        pre[i]=id[i]=0;
        vis[i]=false;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u[i],&v[i],&w[i]);
        ban[i]=false;
        g[u[i]].push_back(i);
    }
    pre[1]=-1;
    q[0]=1;
    int r=1;
    for(int l=0;l<r;++l){
        for(int &e:g[q[l]]){
            if(pre[v[e]])continue;
            pre[v[e]]=e;
            q[r++]=v[e];
        }
    }
    int len=0;
    for(int x=n;x!=1;x=u[pre[x]]){
        a[++len]=pre[x];
        ban[pre[x]]=true;
    }
    reverse(a+1,a+len+1);
    for(int i=1;i<=len;++i){
        id[v[a[i]]]=i;
    }
    int l=0,mx=0;
    r=0;
    ll sum=0;
    for(int i=1;i<=len;++i){
        int x=u[a[i]];
        if(!vis[x]){
            vis[x]=true;
            q[r++]=x;
        }
        while(l<r){
            int y=q[l++];
            mx=max(mx,id[y]);
            for(int &e:g[y]){
                if(ban[e] || vis[v[e]])continue;
                vis[v[e]]=true;
                q[r++]=v[e];
            }
        }
        if(mx<i)sum+=w[a[i]];
    }
    printf("%lld\n",(sum+k-1)/k);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
