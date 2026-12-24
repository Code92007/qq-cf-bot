#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int n,m,d[N];

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=2;i<=n;++i){
            scanf("%d",&d[i]);
        }
        for(int i=1;i<=m;++i){
            int u,v;
            scanf("%d%d",&u,&v);
            printf("%d%c",d[u]^d[v],i==m?'\n':' ');
        }
    }
    return 0;
}
