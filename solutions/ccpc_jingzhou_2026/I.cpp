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

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k;
        string s;
        scanf("%d%d",&n,&k),read(s);

        int l=0,r=n-1;
        int rem=k/2;

        while(rem>0 && l<r) {
            while(l<r && s[l]=='0') {
                ++l;
            }
            while(l<r && s[r]=='1') {
                --r;
            }

            if(l>=r) {
                break;
            }

            swap(s[l],s[r]);
            ++l;
            --r;
            --rem;
        }

        printf("%s\n",(s).c_str());
    }

    return 0;
}
