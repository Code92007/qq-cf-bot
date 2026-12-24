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

int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        string a,b;
        read(a),read(b);
        vector<int>parity(n+1),dfn(n+1),lo(n+1),fa(n+1,-1),
            pe(n+1,-1),ptr(n+1);
        int last=0;
        for(int i=0;i<n;++i) {
            int x=(a[i]-'0')^(b[i]-'0');
            parity[i]=last^x;
            last=x;
        }
        parity[n]=last;
        vector<vector<pair<int,int>>>g(n+1);
        for(int i=0,l,r;i<m;++i) {
            scanf("%d%d",&l,&r);
            --l;
            g[l].push_back({r,i});
            g[r].push_back({l,i});
        }
        string ans(m,'1');
        int timer=0;
        bool possible=true;
        for(int root=0;root<=n;++root) {
            if(!dfn[root]) {
                vector<int>stack{root};
                dfn[root]=lo[root]=++timer;
                while(!stack.empty()) {
                    int u=stack.back();
                    if(ptr[u]<(int)g[u].size()) {
                        auto [v,e]=g[u][ptr[u]++];
                        if(e==pe[u]) {
                            continue;
                        }
                        if(!dfn[v]) {
                            fa[v]=u;
                            pe[v]=e;
                            dfn[v]=lo[v]=++timer;
                            stack.push_back(v);
                        }
                        else {
                            lo[u]=min(lo[u],dfn[v]);
                        }
                    }
                    else {
                        stack.pop_back();
                        if(fa[u]>=0) {
                            int p=fa[u];
                            if(lo[u]>dfn[p] && parity[u]) {
                                ans[pe[u]]='0';
                            }
                            lo[p]=min(lo[p],lo[u]);
                            parity[p]^=parity[u];
                        }
                    }
                }
                if(parity[root]) {
                    possible=false;
                }
            }
        }
        if(!possible) {
            ans.assign(m,'0');
        }
        printf("%s\n",(ans).c_str());
    }
}
