#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int sc(const vector<ll>&a,ll d) {
    const int n=static_cast<int>(a.size());

    // first[i] is the first right neighbor, or -1 if there is none.
    vector<int>first(n,-1);
    vector<int>delta(n+1,0);

    bool ho=false;
    bool ht=false;
    int l=0,r=0;

    for(int i=0;i<n;++i) {
        const ll t1=a[i]+d;
        const ll t2=a[i]+2LL*d;
        const ll t3=a[i]+3LL*d;

        while(l<n && a[l]<t1) {
            ++l;
        }
        while(r<n && a[r]<t2) {
            ++r;
        }

        // All right neighbors of i form [left, right).
        if(l<r) {
            ho=true;
            first[i]=l;

            // Mark boundaries left, ..., right - 2 as equalities.
            ++delta[l];
            --delta[r-1];
        }

        if(r<n && a[r]<t3) {
            ht=true;
        }
    }

    if(!ho) {
        return 1;
    }
    if(!ht) {
        return 2;
    }

    vector<int>bel(n,0);
    int cc=1;
    int coverage=0;

    for(int lim=0;lim+1<n;++lim) {
        coverage+=delta[lim];
        if(coverage==0) {
            ++cc;
        }
        bel[lim+1]=cc-1;
    }

    vector<vector<int>>graph(cc);
    for(int i=0;i<n;++i) {
        if(first[i]==-1) {
            continue;
        }

        const int u=bel[i];
        const int v=bel[first[i]];
        if(u==v) {
            return 3;
        }

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector<int>color(cc,-1);
    vector<int>bfs;
    bfs.reserve(cc);

    for(int start=0;start<cc;++start) {
        if(color[start]!=-1) {
            continue;
        }

        bfs.clear();
        bfs.push_back(start);
        color[start]=0;

        for(size_t head=0;head<bfs.size();++head) {
            const int u=bfs[head];
            for(int v:graph[u]) {
                if(color[v]==-1) {
                    color[v]=color[u]^1;
                    bfs.push_back(v);
                }
                else if(color[v]==color[u]) {
                    return 3;
                }
            }
        }
    }

    return 2;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll d;
        scanf("%d%lld",&n,&d);

        vector<ll>a(n);
        for(ll&x:a) {
            scanf("%lld",&x);
        }

        printf("%d\n",sc(a,d));
    }
    return 0;
}
