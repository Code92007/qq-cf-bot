#include<bits/stdc++.h>
using namespace std;

int main(){
    int T,n;
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        if(n==3) puts("6 15 10");
        else{
            printf("6 3 6");
            for(int i=3;i<n;i++){
                printf(" 2");
            }
            puts("");
        }
    }
    return 0;
}
