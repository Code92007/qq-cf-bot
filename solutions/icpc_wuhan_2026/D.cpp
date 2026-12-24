#include<bits/stdc++.h>
using namespace std;
int main() {

    int n,m;
    scanf("%d%d",&n,&m);
    vector<int>a(n);
    int root=-1,zeros=0;
    for(int i=0;i<n;++i) {
        scanf("%d",&a[i]);
        if(!a[i]) {
            root=i,++zeros;
        }
    }
    vector<vector<int>>g(n);
    for(auto&v:g) {
        int d;
        scanf("%d",&d);
        v.resize(d);
        for(int&x:v) {
            scanf("%d",&x);
            --x;
        }
        sort(v.begin(),v.end(),[&](int x,int y) { return a[x]<a[y];});
    }
    if(zeros!=1) {
        printf("%d\n",-1);
        return 0;
    }
    vector<int>dep(n,-1),ptr(n),st{root};
    dep[root]=0;
    bool ok=true;
    while(!st.empty() && ok) {
        int u=st.back();
        if(ptr[u]==(int)g[u].size()) {
            st.pop_back();
            continue;
        }
        int v=g[u][ptr[u]++];
        if(dep[v]>=0) {
            continue;
        }
        dep[v]=dep[u]+1;
        if(dep[v]!=a[v]) {
            ok=false;
        }
        else {
            st.push_back(v);
        }
    }
    if(!ok || dep!=a) {
        printf("%d\n",-1);
        return 0;
    }
    printf("%d\n",root+1);
    for(auto&v:g) {
        for(int x:v) {
            printf("%d ",x+1);
        }
        printf("\n");
    }
}
