#include<bits/stdc++.h>
using namespace std;

int main() {
        
    int n;
    if(!(scanf("%d",&n)==1)) {
        return 0;
    }

    vector<int>head(n+1,-1);
    vector<int>to(2*(n-1)),nxt(2*(n-1));
    int cnt=0;

    auto add=[&](int u,int v) {
        to[cnt]=v;
        nxt[cnt]=head[u];
        head[u]=cnt++;
    };

    for(int i=0;i<n-1;++i) {
        int u,v;
        scanf("%d",&u);
        scanf("%d",&v);
        add(u,v);
        add(v,u);
    }

    enum State { A=0,B=1,C=2,D=3 };
    vector<int>state(n+1),S(n+1);
    vector<int>fa(n+1),order;
    order.reserve(n);

    auto calc=[&](int v) -> int {
        if(state[v]==A) {
            return 1;
        }
        if(state[v]==B) {
            return 2;
        }
        if(state[v]==C) {
            return 0;
        }
        static const int trans[4]={0,3,1,2};
        return trans[S[v]];
    };

    auto build=[&](int root) {
        order.clear();
        fa[root]=0;
        order.push_back(root);

        for(int i=0;i<(int)order.size();++i) {
            int u=order[i];
            for(int e=head[u];e!=-1;e=nxt[e]) {
                int v=to[e];
                if(v==fa[u]) {
                    continue;
                }
                fa[v]=u;
                order.push_back(v);
            }
        }

        for(int i=n-1;i>=0;--i) {
            int u=order[i];
            bool ha=false,hb=false,hd=false;
            int merged=0;

            for(int e=head[u];e!=-1;e=nxt[e]) {
                int v=to[e];
                if(v==fa[u]) {
                    continue;
                }
                ha|=state[v]==A;
                hb|=state[v]==B;
                hd|=state[v]==D;
                merged|=calc(v);
            }

            if(hd || (ha && hb)) {
                state[u]=D;
            }
            else if(ha) {
                state[u]=B;
            }
            else if(hb) {
                state[u]=C;
            }
            else {
                state[u]=A;
            }
            S[u]=merged;
        }
    };

    int root=1;
    build(root);

    if(state[root]==B || state[root]==C) {
        printf("%d%c",1,'\n');
        printf("%d%c",n,' ');
        for(int v=1;v<=n;++v) {
            printf("%d%c",v,v==n?'\n':' ');
        }
        return 0;
    }

    int ac=0,fa1=-1;
    for(int e=head[root];e!=-1;e=nxt[e]) {
        int v=to[e];
        if(calc(v)!=0) {
            ++ac;
            if(fa1==-1) {
                fa1=v;
            }
        }
    }

    if(S[root]!=3 && ac<2) {
        int nr=(ac==0?to[head[root]]:fa1);
        root=nr;
        build(root);
        // The new root is guaranteed to have mask 3.
    }

    int fc=-1;
    if(S[root]!=3) {
        // There are at least two active branches of the same kind.
        for(int e=head[root];e!=-1;e=nxt[e]) {
            int v=to[e];
            if(calc(v)!=0) {
                fc=v;
                break;
            }
        }
    }

    // Modes 0/1: put the whole rooted subtree into that answer.
    // Modes 2/3: canonical split, with global swap flag 0/1.
    vector<int>mode(n+1,-1);
    vector<int>ans[2];
    ans[0].reserve(n);
    ans[1].reserve(n);
    mode[root]=2;

    for(int u:order) {
        if(mode[u]<2) {
            ans[mode[u]].push_back(u);
        }
        else {
            ans[0].push_back(u);
            ans[1].push_back(u);
        }

        for(int e=head[u];e!=-1;e=nxt[e]) {
            int v=to[e];
            if(v==fa[u]) {
                continue;
            }

            if(mode[u]<2) {
                mode[v]=mode[u];
                continue;
            }

            int gs=mode[u]-2;
            int ef=(u==root && v==fc)?1:0;

            if(state[v]==D) {
                int ls=(S[v]==2?0:1);
                mode[v]=2+(gs^ls^ef);
            }
            else {
                // A goes to the first side, B to the second.
                // A C branch is neutral and is put into the first side.
                int side=(state[v]==B?1:0);
                mode[v]=side^gs^ef;
            }
        }
    }

    printf("%d%c",2,'\n');
    for(int side=0;side<2;++side) {
        int sz=(int)ans[side].size();
        printf("%d%c",sz,' ');
        for(int i=0;i<sz;++i) {
            printf("%d%c",ans[side][i],i+1==sz?'\n':' ');
        }
    }
    return 0;
}
