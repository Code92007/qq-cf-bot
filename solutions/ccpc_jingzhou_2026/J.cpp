#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge {
    int to;
    int next;
    int val;
};

int main() {

    int n,m;
    scanf("%d%d",&n,&m);

    vector<int>head(n,-1);
    vector<Edge>edges;
    edges.reserve(2*m);

    auto add=[&](int u,int v,int w) {
        edges.push_back({v,head[u],w});
        head[u]=static_cast<int>(edges.size())-1;
    };

    for(int i=0;i<m;++i) {
        int u,v,a,b;
        scanf("%d%d%d%d",&u,&v,&a,&b);
        --u;
        --v;
        int w=b-a;
        add(u,v,w);
        add(v,u,-w);
    }

    const int UNVISITED=numeric_limits<int>::max();
    vector<int>potential(n,UNVISITED);
    vector<int>que;
    que.reserve(n);

    potential[0]=0;
    que.push_back(0);

    for(size_t pos=0;pos<que.size();++pos) {
        int u=que[pos];
        for(int id=head[u];id!=-1;id=edges[id].next) {
            int v=edges[id].to;
            int expected=potential[u]+edges[id].val;

            if(potential[v]==UNVISITED) {
                potential[v]=expected;
                que.push_back(v);
            }
            else if(potential[v]!=expected) {
                printf("%d\n",-1);
                return 0;
            }
        }
    }

    int mp=*min_element(potential.begin(),potential.end());
    ll ans=0;
    for(int p:potential) {
        ans+=static_cast<ll>(p)-mp;
    }

    printf("%lld\n",ans);
    return 0;
}
