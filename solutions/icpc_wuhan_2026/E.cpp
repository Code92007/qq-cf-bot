#include<bits/stdc++.h>
using namespace std;
int n,t,ans;
int ask(int op,int l,int r){
    printf("? %d %d %d\n",op,l,r);
    fflush(stdout);
    int x;
    if(scanf("%d",&x)!=1 || x<0)exit(0);
    return x;
}
bool same(int len){
    if(len>t)return false;
    if(len==1)return true;
    return ask(1,t-len+1,t);
}
bool longpal(int len){
    if(len>t)return false;
    return ask(2,t,len);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        ans=0;
        for(t=1;t<=n;++t){
            int x=ans;
            if(longpal(3*x+5)){
                if(same(x+2)){
                    ans+=longpal(3*x+6)?2:1;
                }
                else if(same(x+1))++ans;
            }
            else if(longpal(3*x+3) && same(x+1))++ans;
            printf("! %d\n",ans);
            fflush(stdout);
        }
    }
    return 0;
}
