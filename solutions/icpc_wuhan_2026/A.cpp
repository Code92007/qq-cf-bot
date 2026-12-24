#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {

    int n,days=1,last=-1;
    scanf("%d",&n);
    string s;
    while(n--) {
        read(s);
        int now=s=="yeshenle"?0:s=="zaoshanghao"?7:-1;
        if(now<0) {
            continue;
        }
        if(now<last) {
            ++days;
        }
        last=now;
    }
    printf("%d\n",days);
}
