#include<bits/stdc++.h>
using namespace std;
const int N=1<<15;
int n,m,id[N],v[N],vis[N],tot;
vector<int> g[N],q,r,ans;
char s[32];

int can(int x){
    return min(x,x^m);
}

void out(int x,char c){
    for(int i=0;i<n;i++){
        s[i]=(x>>i&1)?c:'-';
    }
    puts(s);
}

int main(){
    if(scanf("%d",&n)!=1) return 0;
    if(n&(n-1)){
        printf("%d 1\n",n);
        out((1<<n)-1,'0');
        return 0;
    }
    if(n==2){
        puts("1 1");
        puts("-F");
        return 0;
    }
    m=(1<<n)-1;
    int p=1<<(n-1),d=__builtin_ctz((unsigned)n);
    fill(id,id+p,-1);
    for(int i=0;i<p;i++){
        if(id[i]>=0) continue;
        int x=i;
        do {
            int y=can(x);
            if(id[y]<0){
                id[y]=tot;
                g[tot].push_back(y);
            }
            x=((x<<1)&m)|(x>>(n-1));
        } while(x!=i);
        tot++;
    }
    for(int i=1;i<p;i++){
        // Coefficient conversion from x to y=x+1.
        int u=i;
        for(int j=1;j<n;j<<=1){
            for(int k=0;k<n;k++){
                if(k&j) u^=(u>>k&1)<<(k^j);
            }
        }
        v[i]=__builtin_ctz((unsigned)u);
    }
    q.push_back(id[1]);
    for(int t=1;!q.empty();t++){
        int x=g[q[0]][0];
        for(int k:q){
            int y=g[k][0];
            if(v[y]>v[x] || (v[y]==v[x] && y<x)) x=y;
        }
        ans.push_back(x);
        r.clear();
        for(int k:q){
            for(int y:g[k]){
                if(x==y) continue;
                int z=id[x^y];
                if(vis[z]==t) continue;
                vis[z]=t;
                r.push_back(z);
            }
        }
        q.swap(r);
    }
    printf("%d %d\n",n/2,d+(int)ans.size());
    for(int i=0;i<d;i++){
        int x=0;
        for(int j=0;j<n;j++){
            if(j>>i&1) x|=1<<j;
        }
        out(x,'0');
    }
    for(int x:ans){
        if(__builtin_popcount((unsigned)x)>n/2) x^=m;
        out(x,'F');
    }
    return 0;
}
