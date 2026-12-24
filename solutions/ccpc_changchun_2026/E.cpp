#include<bits/stdc++.h>
using namespace std;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,a,b,c;
        scanf("%d%d%d%d",&n,&a,&b,&c);
        if(!a && !c) {
            printf("%d\n",-1);
            continue;
        }
        vector<pair<int,int>>edges;
        vector<int>order;
        int used=0;
        if(!c) {
            used=b+2;
            for(int i=1;i<used;++i) {
                edges.push_back({i,i+1});
            }
            for(int i=1;i<=used;i+=2) {
                order.push_back(i);
            }
            for(int i=(used/2)*2;i>=2;i-=2) {
                order.push_back(i);
            }
            for(int j=0;j<a-1;++j) {
                edges.push_back({order.back(),++used});
                order.push_back(used);
            }
        }
        else {
            array<int,3>seed;
            if(a && b) {
                seed={1,1,1};
                edges={{1,2},{2,3},{1,4}};
                order={1,2,4,3};
            }
            else if(a>=2) {
                seed={2,0,1};
                edges={{1,2},{2,3},{1,4}};
                order={1,2,3,4};
            }
            else if(b>=2) {
                seed={0,2,1};
                edges={{1,2},{2,3},{1,4}};
                order={1,3,4,2};
            }
            else if(a) {
                seed={1,0,4};
                edges={{1,2},{2,3},{1,4},{1,6},{4,5}};
                order={1,2,5,6,3,4};
            }
            else if(b) {
                seed={0,1,5};
                edges={{1,2},{2,3},{1,5},{1,7},{3,4},{5,6}};
                order={1,4,2,6,7,3,5};
            }
            else {
                seed={0,0,7};
                edges={{1,2},{2,3},{3,4},{2,5},{1,6},{6,7},{1,8}};
                order={1,4,5,6,3,8,7,2};
            }
            used=order.size();
            vector<vector<int>>g(used+1);
            for(auto [u,v]:edges) {
                g[u].push_back(v);
                g[v].push_back(u);
            }
            int x=order.back(),p=-1,q=-1;
            for(int v:g[x]) {
                for(int w:g[v]) {
                    if(w!=x) {
                        p=v;
                        q=w;
                    }
                }
            }
            array<int,3>l={a-seed[0],b-seed[1],c-seed[2]};
            for(int d=1;d<=3;++d) {
                while(l[d-1]--) {
                    int y=++used;
                    if(d==1) {
                        edges.push_back({x,y});
                        q=p;
                        p=x;
                        x=y;
                    }
                    else if(d==2) {
                        edges.push_back({p,y});
                        x=y;
                    }
                    else {
                        edges.push_back({q,y});
                        int op=p;
                        p=q;
                        q=op;
                        x=y;
                    }
                    order.push_back(y);
                }
            }
        }
        for(auto [u,v]:edges) {
            printf("%d %d\n",u,v);
        }
        for(int i=0;i<n;++i) {
            if(i) {
                printf(" ");
            }
            printf("%d",order[i]);
        }
        printf("\n");
    }
}
