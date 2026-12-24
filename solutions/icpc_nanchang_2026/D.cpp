#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n,bad[N];
char s[N],t[N];

void sol(){
    scanf("%d%s",&n,s);
    char *a=s,*b=t;
    int x=strlen(a),mx=x;
    fill(bad+1,bad+x+1,0);
    for(int i=2;i<=n;++i){
        scanf("%s",b);
        int y=strlen(b),l=0,c=0;
        if(y>mx){
            fill(bad+mx+1,bad+y+1,0);
            mx=y;
        }
        while(l<min(x,y) && a[l]==b[l]){
            ++l;
        }
        for(int k=1;k<=l;++k){
            if(a[x-k]!=b[y-k])c=a[x-k]-b[y-k];
            if(2*k<x && 2*k<y)bad[k]|=(c>=0);
            else if(2*k>=x && 2*k<y && k<x)bad[k]=1;
        }
        swap(a,b);
        x=y;
    }
    int k=1;
    while(bad[k]){
        ++k;
    }
    printf("%d\n",k);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
