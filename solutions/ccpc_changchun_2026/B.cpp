#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Edge {
    int to,rev,cap;
    ll cost,step;
};
int main() {

    int n,m,W,H,K;
    scanf("%d%d%d%d%d",&n,&m,&W,&H,&K);
    int slots=n*m,t=W+H+1+slots,N=t+1;
    vector<int>fa(W+H+1);
    for(int i=1;i<=W+H;++i) {
        scanf("%d",&fa[i]);
    }
    vector<ll>val(W+1);
    for(int i=1;i<=W;++i) {
        scanf("%lld",&val[i]);
    }
    vector<vector<Edge>>g(N);
    auto add=[&](int u,int v,int cap,ll step) {
        int a=g[u].size(),b=g[v].size();
        g[u].push_back({v,b,cap,0,step});
        g[v].push_back({u,a,0,step,step});
    };
    for(int i=1;i<=W;++i) {
        add(fa[i],i,K,val[i]-val[fa[i]]);
    }
    for(int i=1;i<=H;++i) {
        int course=W+i;
        add(fa[course],course,1,0);
        int count;
        scanf("%d",&count);
        while(count--) {
            int day,time;
            scanf("%d%d",&day,&time);
            add(course,W+H+1+(day-1)*m+time-1,1,0);
        }
    }
    for(int s=W+H+1;s<t;++s) {
        add(s,t,1,0);
    }
    const ll INF=1LL<<62;
    vector<ll>potential(N),dist(N);
    vector<int>pv(N),pe(N);
    ll ans=0;
    for(int flow=0;flow<K;++flow) {
        fill(dist.begin(),dist.end(),INF);
        dist[0]=0;
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,
                       greater<pair<ll,int>>>
            pq;
        pq.push({0,0});
        while(!pq.empty()) {
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dist[u]) {
                continue;
            }
            for(int j=0;j<(int)g[u].size();++j) {
                auto&e=g[u][j];
                if(!e.cap) {
                    continue;
                }
                ll nd=d+e.cost+potential[u]-potential[e.to];
                if(nd<dist[e.to]) {
                    dist[e.to]=nd;
                    pv[e.to]=u;
                    pe[e.to]=j;
                    pq.push({nd,e.to});
                }
            }
        }
        if(dist[t]==INF) {
            printf("%d\n",-1);
            return 0;
        }
        for(int i=0;i<N;++i) {
            if(dist[i]<INF) {
                potential[i]+=dist[i];
            }
        }
        for(int v=t;v;v=pv[v]) {
            auto&e=g[pv[v]][pe[v]];
            auto&back=g[v][e.rev];
            ans+=e.cost;
            --e.cap;
            ++back.cap;
            e.cost+=e.step;
            back.cost-=e.step;
        }
    }
    printf("%lld\n",ans);
}
