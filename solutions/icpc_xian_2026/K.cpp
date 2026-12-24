#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=5e5+10,B=16;

int n,m,k,u[M],v[M],p[N],lo[N],hi[N],id[N],ord[N],deg[N];
int q[2][N],l[2],r[2],nb[N],rem,sz,step;
char op[10],s[M];
vector<int> g[N];
bool enc;

int pop(int b) {
    while(l[b]<r[b]) {
        int v=q[b][l[b]++];
        if(!p[v] && deg[v]==b)return v;
    }
    return 0;
}

void put(int u,int v) {
    p[u]=++step,p[v]=n+1-step;
    for(int w:g[u]) {
        --rem;
        --deg[w];
        if(!p[w] && deg[w]<2) {
            int b=deg[w];
            q[b][r[b]++]=w;
        }
    }
}

int main() {
    scanf("%9s%d%d",op,&n,&m);
    enc=(op[0]=='f');
    k=n/2;
    for(int i=1;i<=m;++i) {
        scanf("%d%d",&u[i],&v[i]);
    }
    if(enc) {
        for(int i=1,x;i<=n;++i) {
            scanf("%d",&x);
            s[i-1]='0'+(x>k);
            if(x>k)ord[n+1-x]=i;
        }
    }
    else scanf("%500000s",s);
    for(int u=1,a=0,b=0;u<=n;++u) {
        if(s[u-1]=='1') {
            hi[b]=u,id[u]=b;
            ++b;
        }
        else lo[a++]=u;
    }
    for(int i=1;i<=m;++i) {
        int a=u[i],b=v[i];
        if(s[a-1]==s[b-1])continue;
        if(s[a-1]=='1')swap(a,b);
        g[a].push_back(b),g[b].push_back(a);
        ++deg[b],++rem;
    }
    for(int i=0;i<k;++i) {
        int u=hi[i],b=deg[u];
        if(b<2)q[b][r[b]++]=u;
    }

    sz=n;
    int j=1;
    while(rem>0) {
        int v=pop(1);
        if(v) {
            for(int u:g[v]) {
                if(!p[u]) {
                    put(u,v);
                    break;
                }
            }
            continue;
        }

        if(enc) {
            while(p[ord[j]] || !deg[ord[j]]) {
                ++j;
            }
            v=ord[j];
            int x=id[v];
            for(int b=0;b<B;++b) {
                s[sz++]='0'+(x>>b&1);
            }
        }
        else {
            int x=0;
            for(int b=0;b<B;++b) {
                x|=(s[sz++]-'0')<<b;
            }
            v=hi[x];
        }

        int d=0;
        for(int u:g[v]) {
            if(!p[u])nb[d++]=u;
        }
        for(int i=0;i+1<d;++i) {
            put(nb[i],pop(0));
        }
        put(nb[d-1],v);
    }

    for(int i=0;i<k;++i) {
        int u=lo[i];
        if(!p[u])put(u,pop(0));
    }

    if(enc) {
        s[sz]=0;
        puts(s);
    }
    else {
        for(int i=1;i<=n;++i) {
            printf("%d%c",p[i],i==n?'\n':' ');
        }
    }
    return 0;
}
