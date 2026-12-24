#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

vector<int>mp(int k,int shift) {
    vector<int>p;
    p.reserve(k);
    for(int i=0;i<k/2;++i) {
        p.push_back((i+shift)%k);
        p.push_back((k-1-i+shift)%k);
    }
    return p;
}

struct Solver {
    int n;
    vector<vector<int>>state;
    vector<int>nxt,pre;

    explicit Solver(int n)
        :n(n),state(n,vector<int>(n,-1)),nxt(n,-1),pre(n,-1) {
        for(int i=0;i<n;++i) {
            state[i][i]=0;
        }
    }

    bool ask(const vector<int>&q) {
        printf("%c",'?');
        for(int v:q) {
            printf(" %d",v+1);
        }
        (printf("\n"),fflush(stdout));

        string s;
        if(!((read(s)))) {
            return false;
        }
        if(s=="-1" || (int)s.size()!=n-1) {
            return false;
        }
        for(int i=0;i+1<n;++i) {
            if(s[i]!='0' && s[i]!='1') {
                return false;
            }
            int u=q[i],v=q[i+1];
            state[u][v]=s[i]-'0';
            if(s[i]=='1') {
                nxt[u]=v;
                pre[v]=u;
            }
        }
        return true;
    }

    void ans(const vector<int>&a) const {
        printf("%c",'!');
        for(int v:a) {
            printf(" %d",v+1);
        }
        (printf("\n"),fflush(stdout));
    }

    // Return the successor array of the unique compatible Hamiltonian cycle,
    // or an empty vector if no such cycle exists.
    vector<int>fc(const vector<int>&p) const {
        vector<vector<int>>adj(n);
        auto ae=[&](int u,int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };

        for(int u=0;u<n;++u) {
            if(nxt[u]!=-1) {
                ae(u,nxt[u]);
            }
        }

        int l=0;
        for(int i=0;i<n;++i) {
            int v=p[i];
            int deg=(nxt[v]!=-1)+(pre[v]!=-1);
            int need=2-deg-l;
            if(i==n-1) {
                if(need!=0) {
                    return {};
                }
            }
            else {
                if(need<0 || need>1) {
                    return {};
                }
                if(need==1) {
                    ae(p[i],p[i+1]);
                }
                l=need;
            }
        }

        for(int v=0;v<n;++v) {
            if(adj[v].size()!=2) {
                return {};
            }
        }

        int start=-1;
        for(int v=0;v<n;++v) {
            if(nxt[v]!=-1) {
                start=v;
                break;
            }
        }
        if(start==-1) {
            return {};
        }

        vector<int>order,seen(n,0);
        int cur=start,pre1=-1;
        for(int step=0;step<n;++step) {
            if(seen[cur]) {
                return {};
            }
            seen[cur]=1;
            order.push_back(cur);
            int to;
            if(step==0) {
                to=nxt[cur];
            }
            else {
                to=(adj[cur][0]==pre1?adj[cur][1]:adj[cur][0]);
            }
            pre1=cur;
            cur=to;
        }
        if(cur!=start) {
            return {};
        }

        vector<int>cn(n,-1);
        for(int i=0;i<n;++i) {
            cn[order[i]]=order[(i+1)%n];
        }
        for(int v=0;v<n;++v) {
            if(nxt[v]!=-1 && nxt[v]!=cn[v]) {
                return {};
            }
        }
        return cn;
    }

    vector<int>qfc(const vector<int>&cn) const {
        vector<int>rn(n,-1),rp(n,-1);
        for(int v=0;v<n;++v) {
            if(nxt[v]==-1) {
                int u=cn[v];
                rn[v]=u;
                rp[u]=v;
            }
        }

        vector<int>q;
        q.reserve(n);
        for(int v=0;v<n;++v) {
            if(rp[v]==-1) {
                for(int u=v;u!=-1;u=rn[u]) {
                    q.push_back(u);
                }
            }
        }
        return q;
    }

    vector<int>re() const {
        vector<int>to(n,-1),from(n,-1);
        for(int u=0;u<n;++u) {
            for(int v=0;v<n;++v) {
                if(state[u][v]==0) {
                    continue;
                }
                if(nxt[u]!=-1 && nxt[u]!=v) {
                    continue;
                }
                if(pre[v]!=-1 && pre[v]!=u) {
                    continue;
                }
                if(to[u]!=-1 || from[v]!=-1) {
                    return {};
                }
                to[u]=v;
                from[v]=u;
            }
        }

        int start=-1;
        for(int v=0;v<n;++v) {
            if(from[v]==-1) {
                if(start!=-1) {
                    return {};
                }
                start=v;
            }
        }
        if(start==-1) {
            return {};
        }

        vector<int>a,seen(n,0);
        for(int v=start;v!=-1;v=to[v]) {
            if(seen[v]) {
                return {};
            }
            seen[v]=1;
            a.push_back(v);
        }
        if((int)a.size()!=n) {
            return {};
        }
        return a;
    }

    bool solve() {
        if(n==2) {
            if(!ask(vector<int>{0,1})) {
                return false;
            }
            if(nxt[0]==1) {
                ans(vector<int>{0,1});
            }
            else {
                ans(vector<int>{1,0});
            }
            return true;
        }

        if(n%2==1) {
            int k=n-1;
            int special=n-1;
            for(int s=0;s<k/2;++s) {
                vector<int>p=mp(k,s);
                vector<int>q=p;
                q.push_back(special);
                if(!ask(q)) {
                    return false;
                }
                reverse(p.begin(),p.end());
                q=p;
                q.push_back(special);
                if(!ask(q)) {
                    return false;
                }
            }

            vector<vector<int>>chains;
            for(int v=0;v<n;++v) {
                if(pre[v]==-1) {
                    vector<int>chain;
                    for(int u=v;u!=-1;u=nxt[u]) {
                        chain.push_back(u);
                    }
                    chains.push_back(move(chain));
                }
            }
            if(chains.size()==2 && chains[1].back()==special) {
                swap(chains[0],chains[1]);
            }
            vector<int>a;
            for(const auto&chain:chains) {
                a.insert(a.end(),chain.begin(),chain.end());
            }
            if((int)a.size()!=n) {
                return false;
            }
            ans(a);
            return true;
        }

        vector<int>reserved=mp(n,0);
        for(int s=1;s<n/2;++s) {
            vector<int>p=mp(n,s);
            if(!ask(p)) {
                return false;
            }
            reverse(p.begin(),p.end());
            if(!ask(p)) {
                return false;
            }
        }

        vector<int>cn=fc(reserved);
        vector<int>lq;
        if(cn.empty()) {
            lq=reserved;
        }
        else {
            lq=qfc(cn);
        }
        if((int)lq.size()!=n) {
            return false;
        }
        if(!ask(lq)) {
            return false;
        }

        vector<int>a=re();
        if((int)a.size()!=n) {
            return false;
        }
        ans(a);
        return true;
    }
};

int main() {

    int T;
    if(!((scanf("%d",&T)==1))) {
        return 0;
    }
    while(T--) {
        int n;
        if(!((scanf("%d",&n)==1))) {
            return 0;
        }
        Solver solver(n);
        if(!solver.solve()) {
            return 0;
        }
    }
    return 0;
}
