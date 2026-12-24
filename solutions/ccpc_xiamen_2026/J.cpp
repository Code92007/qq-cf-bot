#include<bits/stdc++.h>
using namespace std;

int main() {
        int T;
    if(!(scanf("%d",&T)==1)) {
        return 0;
    }

    while(T--) {
        int n;
        scanf("%d",&n);

        const int cnt=2*(n-1);
        vector<int>head(n+1,-1);
        vector<int>to(cnt),ne(cnt);
        vector<int>deg(n+1,0);
        int ei=0;

        auto add=[&](int u,int v) {
            to[ei]=v;
            ne[ei]=head[u];
            head[u]=ei++;
            ++deg[u];
        };

        for(int i=0;i<n-1;++i) {
            int u,v;
            scanf("%d",&u);
            scanf("%d",&v);
            add(u,v);
            add(v,u);
        }

        vector<int>fa(n+1,0);
        vector<int>order;
        order.reserve(n);
        order.push_back(1);

        // Every parent appears before its children.
        for(size_t i=0;i<order.size();++i) {
            int u=order[i];
            for(int e=head[u];e!=-1;e=ne[e]) {
                int v=to[e];
                if(v==fa[u]) {
                    continue;
                }
                fa[v]=u;
                order.push_back(v);
            }
        }

        vector<int>f0(n+1,0),f1(n+1,0);
        vector<int>fc(n+1,0);

        for(int i=n-1;i>=0;--i) {
            int u=order[i];
            int base=0;
            int fc1=0;
            for(int e=head[u];e!=-1;e=ne[e]) {
                int v=to[e];
                if(v==fa[u]) {
                    continue;
                }
                base+=f1[v];
                if(f0[v]==f1[v]) {
                    ++fc1;
                }
            }
            fc[u]=fc1;
            int threshold=(deg[u]+1)/2;
            f0[u]=base+(fc1<threshold);
            f1[u]=base+(fc1<threshold-1);
            // f1[1] is computed uniformly but is never used.
        }

        vector<unsigned char>assisted(n+1,0);
        vector<int>ans;
        ans.reserve(f0[1]);

        for(int u:order) {
            int required=(deg[u]+1)/2-int(assisted[u]);
            bool selected=(fc[u]<required);
            if(selected) {
                ans.push_back(u);
            }

            for(int e=head[u];e!=-1;e=ne[e]) {
                int v=to[e];
                if(v==fa[u]) {
                    continue;
                }
                assisted[v]=
                    static_cast<unsigned char>(selected || (f0[v]!=f1[v]));
            }
        }

        string output;
        output.reserve(ans.size()*8+32);
        output+=to_string(ans.size());
        output.push_back('\n');
        for(size_t i=0;i<ans.size();++i) {
            if(i!=0) {
                output.push_back(' ');
            }
            output+=to_string(ans[i]);
        }
        output.push_back('\n');
        fwrite(output.data(),1,output.size(),stdout);
    }
    return 0;
}
