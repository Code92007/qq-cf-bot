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
    scanf("%d",&n);

    vector<int>rc(n);
    vector<char>rc1(n);
    string now(n,'.');

    for(int i=0;i<n;++i) {
        string row;
        read(row);
        for(int j=0;j<n;++j) {
            if(row[j]!='.') {
                rc[i]=j;
                rc1[i]=row[j];
                now[j]=row[j];
            }
        }
    }

    for(int i=0;i<n;++i) {
        printf("%s\n",(now).c_str());
        if(i==n-1) {
            break;
        }

        char removed=rc1[i];
        int l=rc[i];
        int r=rc[i];

        while(l>0 && now[l-1]==removed) {
            --l;
        }
        while(r+1<n && now[r+1]==removed) {
            ++r;
        }

        // At least two colors remain, so an adjacent interval exists.
        char receiver=(l>0)?now[l-1]:now[r+1];
        for(int j=l;j<=r;++j) {
            now[j]=receiver;
        }
    }

    return 0;
}
