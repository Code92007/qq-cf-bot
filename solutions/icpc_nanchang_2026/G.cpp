#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n,cnt;
bool vis[N];

int ask(int op,int x){
    printf("? %d %d\n",op,x);
    fflush(stdout);
    int v;
    if(scanf("%d",&v)!=1 || v==-1)exit(0);
    return v;
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=min(n,1000);++i){
        vis[i]=ask(1,i);
    }
    for(int i=1000;i<=n;i+=1000){
        vis[ask(2,i)]=true;
    }
    for(int i=1;i<=n;++i){
        cnt+=vis[i];
    }
    printf("! %d",cnt);
    for(int i=1;i<=n;++i){
        if(vis[i])printf(" %d",i);
    }
    puts("");
    fflush(stdout);
    return 0;
}
