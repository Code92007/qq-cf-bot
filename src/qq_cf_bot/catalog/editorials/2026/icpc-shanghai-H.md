# H 关掉所有的灯

本地验证通过。4097 次子进程交互检查，覆盖 12 盏以内的全部偶数亮灯初态及 10 万盏灯的上限。 [QOJ #3644993 · AC](https://qoj.ac/submission/3644993)

## 题意

在观察总亮灯数变化的条件下，每次同时翻转两盏灯，按交互协议关闭所有灯。

## 题解

从左向右处理，总是把已处理部分中仍亮着的灯放在集合里。集合非空时，取出其中一盏与下一盏新灯一起翻转。旧灯一定熄灭。回复为 0 时新灯亮起，把它加入集合；回复为 −2 时两灯均已熄灭。这样一次操作确定了一盏新灯，集合大小至多保持原值。

集合为空时，取两盏新灯 A、B 翻转。若变化为 +2 或 −2，两灯现在都亮或都灭，可以立即登记结果。若变化为 0，翻转后 A、B 的状态相反。由于亮灯总数始终是偶数，此时一定还有第三盏新灯 C。翻转 A、C。如果变化为 +2，则此前 A、C 均灭，B 亮，翻转后三盏全亮；变化为 −2 时则三盏全灭。若再次得到 0，A 被翻转后与 B 同状态，而且 C 与它们相反。此时翻转 A、B，一定得到 +2 或 −2，三盏最终分别全亮或全灭。把亮灯登记即可。

若只余一盏新灯且集合为空，则其余灯都灭，由偶性知它也灭。每次扩充已处理部分，查询数最多等于新处理的灯数。集合只在原本为空时才会扩充到两盏或三盏，其他时候只减不增，所以最终大小至多为 3。所有灯都已处理，集合大小为偶数，只可能是 0 或 2。后一种情况再翻转这两盏，便可输出 over。

最多使用 n+1 次操作，计算时间 O(n)，额外空间 O(1)。每条指令均换行并刷新标准输出。

## 代码

```cpp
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
```
