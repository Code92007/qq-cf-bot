#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5,B=90;
int n,m,x[N],y[N],a[B],b[B],c[N];
bool used[N];

void ask(vector<int> &v){
    printf("? %d",(int)v.size());
    for(int i:v)printf(" %d",i);
    puts("");
    fflush(stdout);
    for(int i=1;i<=n;i++)if(scanf("%d",&c[i])!=1)exit(0);
}

int main(){
    if(scanf("%d%d",&n,&m)!=2)return 0;
    for(int i=1;i<=n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        x[i]=((u+v)%B+B)%B;
        y[i]=((u-v)%B+B)%B;
        a[x[i]]++;
        b[y[i]]++;
    }
    for(int i=1,u,v;i<=m;i++)scanf("%d%d",&u,&v);
    int r=0,s=0;
    for(int i=0;i<B;i++){
        for(int j=i%2;j<B;j+=2){
            if(a[i]+b[j]<a[r]+b[s])r=i,s=j;
        }
    }
    vector<int> q;
    for(int i=1;i<=n;i++){
        if(x[i]==r || y[i]==s){
            used[i]=true;
            q.push_back(i);
        }
    }
    ask(q);
    q.clear();
    for(int i=1;i<=n;i++){
        if(!used[i] && c[i] && x[i]%2==r%2)q.push_back(i);
    }
    ask(q);
    printf("!");
    for(int i=1;i<=n;i++)if(c[i])printf(" %d",i);
    puts("");
    fflush(stdout);
    return 0;
}
