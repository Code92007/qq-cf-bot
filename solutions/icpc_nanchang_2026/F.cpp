#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,p[N],a[N],b[N],dp[N][N];
bool vis[N],peak[N];

int sol(int x){
    int m=0,k=0;
    while(!vis[x]){
        vis[x]=true;
        a[++m]=x;
        x=p[x];
    }
    if(m==1)return 0;
    a[0]=a[m];
    a[m+1]=a[1];
    for(int i=1;i<=m;++i){
        if((a[i]-a[i-1])*(a[i]-a[i+1])>0){
            b[++k]=a[i];
            peak[k]=a[i]>a[i-1];
        }
    }
    for(int l=k;l>=1;--l){
        for(int r=l;r<=k;++r){
            int &v=dp[l][r];
            v=dp[l+1][r];
            for(int i=l+1;i<=r;i+=2){
                if((b[l]<b[i])!=peak[l])continue;
                v=max(v,1+dp[l+1][i-1]+dp[i+1][r]);
            }
        }
    }
    return m-1-k/2+dp[1][k];
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<=n;++i){
            scanf("%d",&p[i]);
            vis[i]=false;
        }
        int ans=0;
        for(int i=1;i<=n;++i){
            if(!vis[i])ans+=sol(i);
        }
        printf("%d\n",ans);
    }
    return 0;
}
