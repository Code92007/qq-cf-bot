#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll>invert(const vector<ll>&a,int rows,int cols,int h,int w) {
    vector<ll>x(a.size());
    auto get=[&](const vector<ll>&v,int i,int j) -> ll {
        return i<0 || j<0?0:v[(size_t)i*cols+j];
    };
    for(int i=0;i<rows;++i) {
        for(int j=0;j<cols;++j) {
            x[(size_t)i*cols+j]=get(a,i,j)-get(a,i-1,j)-
                                     get(a,i,j-1)+get(a,i-1,j-1)+
                                     get(x,i-h,j)+get(x,i,j-w)-
                                     get(x,i-h,j-w);
        }
    }
    return x;
}
struct Edge {
    int u,v;
    ll count;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,r1,c1,r2,c2;
        scanf("%d%d%d%d%d%d",&n,&m,&r1,&c1,&r2,&c2);
        int h=r2-r1+1,w=c2-c1+1,N=n-h+1,M=m-w+1;
        vector<ll>H((size_t)n*(m-1)),V((size_t)(n-1)*m);
        for(auto&v:H) {
            scanf("%lld",&v);
        }
        for(auto&v:V) {
            scanf("%lld",&v);
        }
        auto X=invert(H,n,m-1,h,w),Y=invert(V,n-1,m,h,w);
        vector<array<int,4>>adj(N*M,array<int,4>{-1,-1,-1,-1});
        vector<Edge>edges;
        vector<ll>deg(N*M);
        ll sum=0;
        bool ok=true;
        auto add=[&](int u,int v,int d1,int d2,ll count) {
            if(!count) {
                return;
            }
            int id=edges.size();
            edges.push_back({u,v,count});
            adj[u][d1]=adj[v][d2]=id;
            deg[u]+=count;
            deg[v]+=count;
            sum+=count;
        };
        for(int i=0;i<n;++i) {
            for(int j=0;j<m-1;++j) {
                ll v=X[(size_t)i*(m-1)+j];
                if(v<0 || (v && (i>=N || j>=M-1))) {
                    ok=false;
                }
                else if(v) {
                    add(i*M+j,i*M+j+1,2,1,v);
                }
            }
        }
        for(int i=0;i<n-1;++i) {
            for(int j=0;j<m;++j) {
                ll v=Y[(size_t)i*m+j];
                if(v<0 || (v && (i>=N-1 || j>=M))) {
                    ok=false;
                }
                else if(v) {
                    add(i*M+j,(i+1)*M+j,0,3,v);
                }
            }
        }
        int start=(r1-1)*M+c1-1,odd=0;
        for(ll d:deg) {
            odd+=d&1;
        }
        if(!deg[start] || (odd!=0 && odd!=2) ||
           (odd==2 && !(deg[start]&1))) {
            ok=false;
        }
        vector<char>seen(N*M);
        vector<int>todo{start};
        seen[start]=1;
        for(size_t at=0;at<todo.size();++at) {
            int u=todo[at];
            for(int e:adj[u]) {
                if(e>=0) {
                    int v=edges[e].u^edges[e].v^u;
                    if(!seen[v]) {
                        seen[v]=1;
                        todo.push_back(v);
                    }
                }
            }
        }
        for(int u=0;u<N*M;++u) {
            if(deg[u] && !seen[u]) {
                ok=false;
            }
        }
        if(!ok) {
            printf("Impossible\n");
            continue;
        }
        vector<int>ptr(N*M);
        vector<pair<int,char>>stack{{start,0}};
        string ans;
        ans.reserve((size_t)sum);
        const string dirs="DLRU";
        while(!stack.empty()) {
            int u=stack.back().first;
            int&d=ptr[u];
            while(d<4 && (adj[u][d]<0 || edges[adj[u][d]].count==0)) {
                ++d;
            }
            if(d==4) {
                char c=stack.back().second;
                stack.pop_back();
                if(c) {
                    ans+=c;
                }
            }
            else {
                auto&e=edges[adj[u][d]];
                --e.count;
                stack.push_back({e.u^e.v^u,dirs[d]});
            }
        }
        reverse(ans.begin(),ans.end());
        printf("%s\n",(ans).c_str());
    }
}
