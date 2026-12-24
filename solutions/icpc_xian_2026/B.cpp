#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,M=N*2,INF=0x3f3f3f3f;

int n,a[N],q[N],fa[N],head[N],cnt;
int to[M],nxt[M],dp[M][2][2];
bool iso[N];

void add(int u,int v) {
    to[cnt]=v,nxt[cnt]=head[u];
    head[u]=cnt++;
}

struct info {
    int sum[2],mn,sm,id;

    void init() {
        sum[0]=sum[1]=0;
        mn=sm=INF,id=-1;
    }

    void push(int e) {
        auto &d=dp[e^1];
        for(int b=0;b<2;++b) {
            sum[b]+=min(d[0][b],d[1][b]);
        }
        int w=d[1][1]-min(d[0][1],d[1][1]);
        if(w<mn) {
            sm=mn,mn=w,id=e;
        }
        else if(w<sm)sm=w;
    }

    int calc(int u,int b,int e,int c,bool all=true) {
        if(a[u]==1 && !b)return INF;
        int res=sum[b];
        if(all && e!=-1)res-=min(dp[e^1][0][b],dp[e^1][1][b]);
        if(!a[u]) {
            res+=2*b;
            if(b && iso[u] && !c) {
                int w=(e==id && e!=-1)?sm:mn;
                if(w>=INF)return INF;
                res+=w;
            }
        }
        else {
            ++res;
            if(a[u]>1 && (b || (e!=-1 && !a[to[e]] && !c))) {
                ++res;
            }
        }
        return res;
    }
};

void send(int u,int e,info &f,bool all=true) {
    for(int b=0;b<2;++b) {
        for(int c=0;c<2;++c) {
            dp[e][b][c]=f.calc(u,b,e,c,all);
        }
    }
}

int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        scanf("%d",&n);
        fill(head+1,head+n+1,-1);
        cnt=0;
        for(int i=1,u,v;i<n;++i) {
            scanf("%d%d",&u,&v);
            add(u,v),add(v,u);
        }
        for(int i=1;i<=n;++i) {
            scanf("%d",&a[i]);
        }
        for(int u=1;u<=n;++u) {
            iso[u]=true;
            for(int e=head[u];e!=-1;e=nxt[e]) {
                if(!a[to[e]])iso[u]=false;
            }
        }
        q[1]=1,fa[1]=-1;
        for(int i=1,r=1;i<=n;++i) {
            int u=q[i];
            for(int e=head[u];e!=-1;e=nxt[e]) {
                if(e==fa[u])continue;
                int v=to[e];
                q[++r]=v,fa[v]=e^1;
            }
        }
        for(int i=n;i>1;--i) {
            int u=q[i],p=fa[u];
            info f;
            f.init();
            for(int e=head[u];e!=-1;e=nxt[e]) {
                if(e!=p)f.push(e);
            }
            send(u,p,f,false);
        }
        int ans=INF;
        for(int i=1;i<=n;++i) {
            int u=q[i];
            info f;
            f.init();
            for(int e=head[u];e!=-1;e=nxt[e]) {
                f.push(e);
            }
            ans=min(ans,f.calc(u,0,-1,0));
            ans=min(ans,f.calc(u,1,-1,0));
            for(int e=head[u];e!=-1;e=nxt[e]) {
                if(e!=fa[u])send(u,e,f);
            }
        }
        printf("%d\n",ans+n);
    }
    return 0;
}
