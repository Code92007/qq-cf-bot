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

    int n;
    string s;
    scanf("%d",&n),read(s);
    int red=0,blue=0;
    for(int i=0;i<n;++i) {
        if(i==0 || s[i]!=s[i-1]) {
            red+=s[i]=='R';
            blue+=s[i]=='B';
        }
    }
    printf("%s\n",(red<=blue?"Red":"Blue"));
}
