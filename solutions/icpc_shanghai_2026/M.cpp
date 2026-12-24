#include<bits/stdc++.h>
using namespace std;
const int V=205,N=10105;
struct Edge{
    int u,v,col,ans;
    bitset<V> ok;
}e[N];
int n,k,m,lft[V][V],rgt[V][V];
int f[V],mat[V][V],g[N],h[N];
bitset<V> cols[V];

void put(int i,int col){
    auto &a=e[i];
    lft[a.u][col]=rgt[a.v][col]=i;
    a.col=col;
}

void paint(int nl,int nr,int d,int tot){
    for(int i=1;i<=m;i++){
        int u=e[i].u,v=e[i].v,a=1,b=1;
        while(lft[u][a])a++;
        while(rgt[v][b])b++;
        if(!lft[u][b]){
            put(i,b);
            continue;
        }
        vector<int> path;
        int col=b,j=lft[u][b];
        while(j){
            path.push_back(j);
            if(col==b)col=a,j=rgt[e[j].v][a];
            else col=b,j=lft[e[j].u][b];
        }
        for(int t:path){
            lft[e[t].u][e[t].col]=0;
            rgt[e[t].v][e[t].col]=0;
        }
        for(int t:path)put(t,e[t].col==a?b:a);
        put(i,b);
    }
    for(int c=1;c<=tot;c++){
        int cur[V]{},mate[V]{};
        for(int u=1;u<=nl;u++)cur[u]=1;
        for(int u=1;u<=nl;u++){
            int x=u;
            while(x && cur[x]<=d){
                int j=lft[x][cur[x]++];
                if(!j || e[j].ans || !e[j].ok[c])continue;
                int &i=mate[e[j].v];
                if(i && e[i].col>e[j].col)continue;
                int old=i;
                i=j;
                x=old?e[old].u:0;
            }
        }
        for(int v=1;v<=nr;v++)if(mate[v])e[mate[v]].ans=c;
    }
}

int main(){
    int p;
    if(scanf("%d%d%d",&p,&n,&k)!=3)return 0;
    m=n*(n+1);
    if(p==1){
        for(int i=1;i<=m;i++){
            int len;
            scanf("%d%d%d%d",&e[i].u,&e[i].v,&h[i],&len);
            while(len--){
                int t;
                scanf("%d",&t);
                e[i].ok.set(t);
            }
        }
        paint(n,n,n+1,k);
        for(int i=1;i<=m;i++)printf("%d%c",e[i].ans,i==m?'\n':' ');
    }else if(p==2){
        for(int j=1;j<=k;j++)scanf("%d",&f[j]);
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=k;j++){
                int x;
                scanf("%d",&x);
                if(!x)continue;
                mat[i][j]=++cnt;
                e[cnt].u=x;
                e[cnt].v=j;
                cols[x].set(f[j]);
            }
        }
        for(int i=1;i<=m;i++)e[i].ok=~cols[e[i].u];
        paint(n,k,n+1,2*n+2);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=k;j++)printf("%d%c",e[mat[i][j]].ans,j==k?'\n':' ');
        }
    }else{
        for(int i=1;i<=m;i++)scanf("%d%d",&g[i],&h[i]);
        for(int i=1;i<=2*n+2;i++){
            for(int j=1;j<=k;j++){
                int x;
                scanf("%d",&x);
                if(!x)continue;
                cols[g[x]].set(j);
                e[x].u=i;
                e[x].v=h[x];
                e[x].col=j;
            }
        }
        for(int i=1;i<=m;i++){
            e[i].ok=cols[g[i]];
            e[i].ok.reset(e[i].col);
        }
        paint(2*n+2,n+1,n,k);
        for(int i=1;i<=m;i++)printf("%d %d\n",e[i].ans,h[i]);
    }
    return 0;
}
