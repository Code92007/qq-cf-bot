#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,int> P;
const int N=1e5+5;
const ll INF=0x3f3f3f3f3f3f3f3fll;
int n,m,k,u[N],v[N],w[N];
ll dis[N];
vector<int> g[N];
priority_queue<P,vector<P>,greater<P>> q;

void sol(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i){
        g[i].clear();
        dis[i]=INF;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u[i],&v[i],&w[i]);
        g[u[i]].push_back(i);
    }
    dis[1]=0;
    q.push({0,1});
    while(!q.empty()){
        auto [d,x]=q.top();
        q.pop();
        if(d!=dis[x])continue;
        for(int &e:g[x]){
            int y=v[e];
            if(dis[y]<=d+w[e])continue;
            dis[y]=d+w[e];
            q.push({dis[y],y});
        }
    }
    printf("%lld\n",dis[n]/k);
    for(int i=1;i<=m;++i){
        int b=dis[u[i]]%k;
        for(int j=0;j<k;++j){
            int z=w[i]/k+((j-b+k)%k<w[i]%k);
            printf("%d%c",z,j==k-1?'\n':' ');
        }
    }
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
