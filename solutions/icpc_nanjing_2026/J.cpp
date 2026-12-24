#include<bits/stdc++.h>
using namespace std;
struct Tables {
    vector<int>slack,dist;
};
struct PathEntry {
    int centroid,dis,branch;
};
struct Solver {
    int n,N,k;
    vector<vector<int>>g,balls;
    vector<char>dead;
    vector<int>fa,size;
    vector<vector<PathEntry>>paths;
    vector<Tables>all,sub;
    Solver(int n_,int k_)
        :n(n_),N(2*n_-1),k(k_),g(N),balls(N),dead(N),fa(N),size(N),
          paths(N),all(N) {
    }
    void build(int entry) {
        vector<int>nodes{entry};
        fa[entry]=-1;
        for(size_t i=0;i<nodes.size();++i) {
            int u=nodes[i];
            for(int v:g[u]) {
                if(!dead[v] && v!=fa[u]) {
                    fa[v]=u;
                    nodes.push_back(v);
                }
            }
        }
        for(int i=(int)nodes.size()-1;i>=0;--i) {
            int u=nodes[i];
            size[u]=1;
            for(int v:g[u]) {
                if(!dead[v] && fa[v]==u) {
                    size[u]+=size[v];
                }
            }
        }
        int sum=nodes.size(),c=entry;
        for(int u:nodes) {
            int largest=sum-size[u];
            for(int v:g[u]) {
                if(!dead[v] && fa[v]==u) {
                    largest=max(largest,size[v]);
                }
            }
            if(largest*2<=sum) {
                c=u;
                break;
            }
        }
        dead[c]=1;
        paths[c].push_back({c,0,-1});
        if(c<n) {
            all[c].dist.push_back(0);
            for(int r:balls[c]) {
                all[c].slack.push_back(r);
            }
        }
        for(int v:g[c]) {
            if(!dead[v]) {
                int branch=sub.size();
                sub.emplace_back();
                vector<tuple<int,int,int>>stack{{v,c,1}};
                while(!stack.empty()) {
                    auto [u,p,d]=stack.back();
                    stack.pop_back();
                    paths[u].push_back({c,d,branch});
                    if(u<n) {
                        all[c].dist.push_back(d);
                        sub[branch].dist.push_back(d);
                        for(int r:balls[u]) {
                            all[c].slack.push_back(r-d);
                            sub[branch].slack.push_back(r-d);
                        }
                    }
                    for(int w:g[u]) {
                        if(w!=p && !dead[w]) {
                            stack.push_back({w,u,d+1});
                        }
                    }
                }
                sort(sub[branch].slack.begin(),sub[branch].slack.end());
                sort(sub[branch].dist.begin(),sub[branch].dist.end());
            }
        }
        sort(all[c].slack.begin(),all[c].slack.end());
        sort(all[c].dist.begin(),all[c].dist.end());
        for(int v:g[c]) {
            if(!dead[v]) {
                build(v);
            }
        }
    }
    int ge(const vector<int>&v,int x) {
        return v.end()-lower_bound(v.begin(),v.end(),x);
    }
    bool covered(int u,int radius) {
        int count=0;
        for(auto p:paths[u]) {
            int need=radius+p.dis;
            count+=ge(all[p.centroid].slack,need);
            if(p.branch>=0) {
                count-=ge(sub[p.branch].slack,need);
            }
            if(count>=k) {
                return true;
            }
        }
        return false;
    }
    int cn(int u,int radius) {
        int count=0;
        for(auto p:paths[u]) {
            int rem=radius-p.dis;
            if(rem<0) {
                continue;
            }
            auto&v=all[p.centroid].dist;
            count+=upper_bound(v.begin(),v.end(),rem)-v.begin();
            if(p.branch>=0) {
                auto&w=sub[p.branch].dist;
                count-=upper_bound(w.begin(),w.end(),rem)-w.begin();
            }
        }
        return count;
    }
    int solve() {
        vector<int>order{0},par(N,-1),dis(N),radii(N);
        par[0]=0;
        for(size_t i=0;i<order.size();++i) {
            int u=order[i];
            for(int v:g[u]) {
                if(v!=par[u]) {
                    par[v]=u;
                    dis[v]=dis[u]+1;
                    order.push_back(v);
                }
            }
        }
        vector<int>slacks;
        for(int u=0;u<n;++u) {
            for(int r:balls[u]) {
                slacks.push_back(r-dis[u]);
            }
        }
        nth_element(slacks.begin(),slacks.begin()+k-1,slacks.end(),
                    greater<int>());
        radii[0]=slacks[k-1];
        build(0);
        int ans=radii[0]>=0?cn(0,radii[0]):0;
        for(size_t i=1;i<order.size();++i) {
            int u=order[i],v1=radii[par[u]]+1;
            radii[u]=covered(u,v1)?v1:v1-2;
            if(radii[u]>=0) {
                ans=max(ans,cn(u,radii[u]));
            }
        }
        return ans;
    }
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,k;
        scanf("%d%d%d",&n,&m,&k);
        Solver s(n,k);
        for(int i=0,u,v;i<n-1;++i) {
            scanf("%d%d",&u,&v);
            --u;
            --v;
            int mid=n+i;
            s.g[u].push_back(mid);
            s.g[mid].push_back(u);
            s.g[v].push_back(mid);
            s.g[mid].push_back(v);
        }
        for(int i=0,u,r;i<m;++i) {
            scanf("%d%d",&u,&r);
            s.balls[u-1].push_back(2*r);
        }
        printf("%d\n",s.solve());
    }
}
