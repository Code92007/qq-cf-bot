#include<bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int>p,s;
    DSU(int n):p(n),s(n,1) {
        iota(p.begin(),p.end(),0);
    }
    int find(int x) {
        while(p[x]!=x) {
            p[x]=p[p[x]];
            x=p[x];
        }
        return x;
    }
    void join(int x,int y) {
        x=find(x);
        y=find(y);
        if(x==y) {
            return;
        }
        if(s[x]<s[y]) {
            swap(x,y);
        }
        p[y]=x;
        s[x]+=s[y];
    }
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        int N=2*n;
        DSU dsu(N);
        vector<int>first(n+1,-1),l1(N),r1(N);
        vector<char>alive(N,1);
        for(int i=0;i<N;++i) {
            int a;
            scanf("%d",&a);
            if(first[a]<0) {
                first[a]=i;
            }
            else {
                dsu.join(i,first[a]);
            }
            l1[i]=i-1;
            r1[i]=i+1;
        }
        queue<pair<int,int>>q;
        for(int i=0;i+1<N;++i) {
            q.push({i,i+1});
        }
        int remain=N;
        string ans(N,'?');
        while(!q.empty()) {
            auto [u,v]=q.front();
            q.pop();
            if(!alive[u] || !alive[v] || r1[u]!=v) {
                continue;
            }
            if(remain>2 && dsu.find(u)==dsu.find(v)) {
                continue;
            }
            ans[u]='(';
            ans[v]=')';
            dsu.join(u,v);
            alive[u]=alive[v]=0;
            remain-=2;
            int l=l1[u],r=r1[v];
            if(l>=0) {
                r1[l]=r;
            }
            if(r<N) {
                l1[r]=l;
            }
            if(l>=0 && r<N) {
                q.push({l,r});
            }
        }
        printf("%s\n",(ans).c_str());
    }
}
