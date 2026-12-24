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
    string role;
    int T;
    read(role),scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        if(role=="cat") {
            int m;
            scanf("%d",&m);
            vector<vector<int>>g(n);
            while(m--) {
                int u,v;
                scanf("%d%d",&u,&v);
                --u;
                --v;
                g[u].push_back(v);
                g[v].push_back(u);
            }
            vector<int>label(n),ptr(n);
            int timer=0;
            for(int root=0;root<n;++root) {
                if(!label[root]) {
                    vector<int>st{root};
                    label[root]=++timer;
                    while(!st.empty()) {
                        int u=st.back();
                        if(ptr[u]==(int)g[u].size()) {
                            ++timer;
                            st.pop_back();
                            continue;
                        }
                        int v=g[u][ptr[u]++];
                        if(label[v]) {
                            continue;
                        }
                        label[v]=++timer;
                        st.push_back(v);
                    }
                }
            }
            for(int i=0;i<n;++i) {
                printf("%d%c",label[i],(i+1==n?'\n':' '));
            }
        }
        else {
            vector<int>at(2*n+1,-1),st;
            for(int i=0;i<n;++i) {
                int b;
                scanf("%d",&b);
                at[b]=i;
            }
            vector<pair<int,int>>edges;
            for(int pos=1;pos<=2*n;++pos) {
                int u=at[pos];
                if(u<0) {
                    st.pop_back();
                }
                else {
                    if(!st.empty()) {
                        edges.push_back({st.back(),u});
                    }
                    st.push_back(u);
                }
            }
            printf("%d\n",(int)(edges.size()));
            for(auto [u,v]:edges) {
                printf("%d %d\n",u+1,v+1);
            }
        }
    }
}
