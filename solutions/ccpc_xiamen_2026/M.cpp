#include<bits/stdc++.h>
using namespace std;
const int M=2e6+10;
char buf[M];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

struct Dinic {
    struct Edge {
        int to,rev,cap;
    };
    vector<vector<Edge>>g;
    vector<int>level,ptr;

    explicit Dinic(int n):g(n),level(n),ptr(n) {
    }

    int add(int u,int v,int cap) {
        int idx=(int)g[u].size();
        int ridx=(int)g[v].size();
        g[u].push_back({v,ridx,cap});
        g[v].push_back({u,idx,0});
        return idx;
    }

    bool bfs(int s,int t) {
        fill(level.begin(),level.end(),-1);
        queue<int>q;
        level[s]=0;
        q.push(s);
        while(!q.empty()) {
            int u=q.front();
            q.pop();
            for(const auto&e:g[u]) {
                if(e.cap>0 && level[e.to]==-1) {
                    level[e.to]=level[u]+1;
                    q.push(e.to);
                }
            }
        }
        return level[t]!=-1;
    }

    int dfs(int u,int t,int pushed) {
        if(u==t || pushed==0) {
            return pushed;
        }
        for(int&i=ptr[u];i<(int)g[u].size();++i) {
            Edge&e=g[u][i];
            if(e.cap<=0 || level[e.to]!=level[u]+1) {
                continue;
            }
            int got=dfs(e.to,t,min(pushed,e.cap));
            if(got==0) {
                continue;
            }
            e.cap-=got;
            g[e.to][e.rev].cap+=got;
            return got;
        }
        return 0;
    }

    int maxflow(int s,int t,int limit) {
        int flow=0;
        while(flow<limit && bfs(s,t)) {
            fill(ptr.begin(),ptr.end(),0);
            while(flow<limit) {
                int got=dfs(s,t,limit-flow);
                if(got==0) {
                    break;
                }
                flow+=got;
            }
        }
        return flow;
    }
};

struct Solver {
    int n,m,N;
    vector<string>grid;
    vector<vector<int>>id;
    vector<char>kind;
    vector<pair<int,int>>edges;
    vector<vector<int>>oa;

    explicit Solver(vector<string>board):grid(move(board)) {
        n=(int)grid.size();
        m=(int)grid[0].size();
        id.assign(n,vector<int>(m,-1));
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(grid[i][j]!='#') {
                    id[i][j]=(int)kind.size();
                    kind.push_back(grid[i][j]);
                }
            }
        }
        N=(int)kind.size();
        oa.assign(N,{});
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(id[i][j]<0) {
                    continue;
                }
                int u=id[i][j];
                if(i+1<n && id[i+1][j]>=0) {
                    int v=id[i+1][j];
                    edges.push_back({u,v});
                    oa[u].push_back(v);
                    oa[v].push_back(u);
                }
                if(j+1<m && id[i][j+1]>=0) {
                    int v=id[i][j+1];
                    edges.push_back({u,v});
                    oa[u].push_back(v);
                    oa[v].push_back(u);
                }
            }
        }
    }

    bool bc() const {
        vector<int>seen(N,0);
        for(int start=0;start<N;++start) {
            if(seen[start]) {
                continue;
            }
            queue<int>q;
            q.push(start);
            seen[start]=1;
            int red=0,blue=0;
            while(!q.empty()) {
                int u=q.front();
                q.pop();
                red+=(kind[u]=='r');
                blue+=(kind[u]=='b');
                for(int v:oa[u]) {
                    if(!seen[v]) {
                        seen[v]=1;
                        q.push(v);
                    }
                }
            }
            if(red==0 || red!=blue) {
                return false;
            }
        }
        return true;
    }

    // a = b = -1 means no contraction. Otherwise a and b are adjacent.
    bool solve(int a,int b,vector<int>&ans) const {
        if(a>=0 && kind[a]==kind[b] && kind[a]!='.') {
            return false;
        }

        vector<int>mp(N,-1);
        int C=0;
        for(int i=0;i<N;++i) {
            if(i!=b) {
                mp[i]=C++;
            }
        }
        if(b>=0) {
            mp[b]=mp[a];
        }

        vector<int>red(C,0),blue(C,0);
        for(int i=0;i<N;++i) {
            red[mp[i]]+=(kind[i]=='r');
            blue[mp[i]]+=(kind[i]=='b');
        }

        vector<int>closed(C,0);
        for(int i=0;i<C;++i) {
            if(red[i]>1 || blue[i]>1) {
                return false;
            }
            closed[i]=(red[i]==1 && blue[i]==1);
        }

        vector<vector<int>>adj(C);
        for(auto [u,v]:edges) {
            u=mp[u];
            v=mp[v];
            if(u==v) {
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int S=2*C,T=S+1;
        Dinic dinic(T+1);
        int need=0;
        for(int i=0;i<C;++i) {
            if(closed[i]) {
                continue;
            }
            dinic.add(2*i,2*i+1,1);
            if(red[i]) {
                dinic.add(S,2*i,1);
                ++need;
            }
            if(blue[i]) {
                dinic.add(2*i+1,T,1);
            }
        }

        struct ArcRef {
            int u,v,index;
        };
        vector<ArcRef>arcs;
        arcs.reserve(2*edges.size());

        auto am=[&](int u,int v) {
            if(closed[u] || closed[v]) {
                return;
            }
            if(blue[u] || red[v]) {
                return;
            }
            int index=dinic.add(2*u+1,2*v,1);
            arcs.push_back({u,v,index});
        };

        for(auto [u,v]:edges) {
            u=mp[u];
            v=mp[v];
            if(u==v) {
                continue;
            }
            am(u,v);
            am(v,u);
        }

        if(dinic.maxflow(S,T,need)!=need) {
            return false;
        }

        vector<int>nxt(C,-1);
        for(const auto&arc:arcs) {
            if(dinic.g[2*arc.u+1][arc.index].cap==0) {
                nxt[arc.u]=arc.v;
            }
        }

        vector<int>label(C,0);
        int regions=0;
        for(int i=0;i<C;++i) {
            if(closed[i]) {
                label[i]=++regions;
            }
        }

        // Extract only paths starting at red vertices; ignore flow cycles.
        for(int i=0;i<C;++i) {
            if(red[i]!=1 || blue[i]!=0) {
                continue;
            }
            int region=++regions;
            int u=i;
            while(true) {
                if(u<0 || label[u]!=0) {
                    return false;
                }
                label[u]=region;
                if(blue[u]) {
                    break;
                }
                u=nxt[u];
            }
        }

        queue<int>q;
        for(int i=0;i<C;++i) {
            if(label[i]!=0) {
                q.push(i);
            }
        }
        while(!q.empty()) {
            int u=q.front();
            q.pop();
            for(int v:adj[u]) {
                if(label[v]==0) {
                    label[v]=label[u];
                    q.push(v);
                }
            }
        }
        for(int i=0;i<C;++i) {
            if(label[i]==0) {
                return false;
            }
        }

        ans.resize(N);
        for(int i=0;i<N;++i) {
            ans[i]=label[mp[i]];
        }
        return true;
    }

    void pp(const vector<int>&ans) const {
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(j) {
                    printf(" ");
                }
                printf("%d",(id[i][j]<0?0:ans[id[i][j]]));
            }
            printf("\n");
        }
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        vector<string>grid(n);
        for(auto&row:grid) {
            read(row);
        }
        Solver solver(move(grid));

        vector<int>first,second;
        if(!solver.bc() || !solver.solve(-1,-1,first)) {
            printf("Invalid\n");
            continue;
        }

        bool multiple=false;
        for(auto [u,v]:solver.edges) {
            if(first[u]==first[v]) {
                continue;
            }
            if(solver.solve(u,v,second)) {
                multiple=true;
                break;
            }
        }

        if(multiple) {
            printf("Multiple\n");
            solver.pp(first);
            solver.pp(second);
        }
        else {
            printf("Unique\n");
            solver.pp(first);
        }
    }
    return 0;
}
