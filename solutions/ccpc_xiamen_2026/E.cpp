#include<bits/stdc++.h>
using namespace std;

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<vector<int>>a(n,vector<int>(n));
        for(int i=0;i<n;++i) {
            for(int j=0;j<n;++j) {
                scanf("%d",&(a[i][j]));
            }
        }

        int K=0;
        for(int i=0;i<n;++i) {
            for(int j=i+1;j<n;++j) {
                K=max(K,a[i][j]);
            }
        }

        vector<int>mandatory(n,0);
        for(int i=0;i<n;++i) {
            for(int j=i+1;j<n;++j) {
                if(a[i][j]==K-1) {
                    mandatory[i]=mandatory[j]=1;
                }
            }
        }

        bool ok=true;
        for(int i=0;i<n;++i) {
            for(int j=i+1;j<n;++j) {
                int expected=K-(mandatory[i] && mandatory[j]);
                if(a[i][j]!=expected) {
                    ok=false;
                }
            }
        }

        vector<int>core,other;
        for(int i=0;i<n;++i) {
            if(mandatory[i]) {
                core.push_back(i);
            }
            else {
                other.push_back(i);
            }
        }

        int c=(int)core.size();
        int d=2*K-n;
        if(c==0) {
            if(n%2!=0 || K!=n/2) {
                ok=false;
            }
        }
        else {
            if(d<=0 || c<d+1 || c>K) {
                ok=false;
            }
        }

        if(!ok) {
            printf("No\n");
            continue;
        }

        vector<pair<int,int>>edges;
        if(c==0) {
            for(int i=1;i<n;++i) {
                edges.emplace_back(i-1,i);
            }
        }
        else {
            int q=c-d;
            int r=K-c;
            int center=core[0];

            for(int i=0;i<q;++i) {
                int connector=other[i];
                edges.emplace_back(center,connector);
                edges.emplace_back(connector,core[i+1]);
            }

            int hub=other[0];
            for(int i=q+1;i<c;++i) {
                edges.emplace_back(hub,core[i]);
            }

            for(int i=0;i<r;++i) {
                int x=other[q+2*i];
                int y=other[q+2*i+1];
                edges.emplace_back(hub,x);
                edges.emplace_back(x,y);
            }
        }

        printf("Yes\n");
        for(auto [u,v]:edges) {
            printf("%d %d\n",u+1,v+1);
        }
    }
    return 0;
}
