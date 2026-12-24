#include<bits/stdc++.h>
using namespace std;

int ask(int x,int y){
    printf("? %d %d\n",x,y);
    fflush(stdout);
    int d;
    if(scanf("%d",&d)!=1)exit(0);
    return d;
}

void sol(){
    int n;
    scanf("%d",&n);
    vector<int> a;
    for(int i=1;i<=n;){
        if(!a.empty()){
            int x=a.back();
            a.pop_back();
            if(ask(x,i)==0)a.push_back(i);
            i++;
        }else{
            if(i==n)break;
            int d=ask(i,i+1);
            if(d==2){
                a.push_back(i);
                a.push_back(i+1);
            }
            if(d!=0){
                i+=2;
                continue;
            }
            d=ask(i,i+2);
            if(d==0)d=ask(i,i+1);
            if(d==2){
                a.push_back(i);
                a.push_back(i+1);
                a.push_back(i+2);
            }
            i+=3;
        }
    }
    if(a.size()==2)ask(a[0],a[1]);
    puts("over");
    fflush(stdout);
}

int main(){
    int t;
    scanf("%d",&t);
    while(t--)sol();
    return 0;
}
