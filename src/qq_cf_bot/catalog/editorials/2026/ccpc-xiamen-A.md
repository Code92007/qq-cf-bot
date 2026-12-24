# A · 舞萌？！

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 1 组样例或独立检查器校验。

## 题意

初始有 $n$ 人排队，你位于队尾。其他人的类型已经确定，你可以选择成为 E 人或 I 人。

- 队首为 I 人时，单独游玩 3 分钟。
- 队首为 E 人，且还有其他 E 人时，与队列中最靠前的另一名 E 人共同游玩 4 分钟。
- 全队只有一名 E 人时，这名 E 人也只能单独游玩 3 分钟。

每局结束后，参加者按出队前的顺序回到队尾。比较两种选择下，你在时间区间 $[0,y)$ 内的总游玩时间。

困难在于 $y$ 最大为 $10^{18}$，不能逐局模拟。我们将证明：经过 $O(n)$ 局的准备后，可以找到一个只包含 $O(n^2)$ 局的确定周期。

## 题解

**核心观察与推导**

**分别计算两种选择**

将最后一个字符分别替换为 `E`、`I`，独立计算你的游玩时间，最后比较即可。

以下固定所有人的类型，设：

- E 人数量为 $m$；
- I 人数量为 $k=n-m$。

玩家使用固定编号，因此能准确判断你是否参加了某一局。

**E 人不超过一名时**

若 $m\le 1$，所有人都只能单人游玩，队列始终循环轮转。

你的第一次开始时间为

$$a=3(n-1),$$

此后每隔 $3n$ 分钟开始一次，每次持续 3 分钟。

若 $y\le a$，答案为 0。否则令 $z=y-a$，答案为

$$3\left\lfloor\frac{z}{3n}\right\rfloor+\min(3,z\bmod 3n).$$

这也覆盖了 $n=1$ 的情况：你一直在游玩，总时间就是 $y$。

下文只考虑 $m\ge 2$，此时每个 E 人都必定双人游玩。

**E 人的循环顺序不变**

忽略所有 I 人，只看队列中的 E 人。

一次双人局会取出当前最靠前的两名 E 人，再将他们按原顺序放到队尾。因此，E 人的线性序列只是向左循环移动两位，**循环相对顺序始终不变**。

所以可以预处理每名 E 人在这个循环中的后继。当队首为 E 人时，其搭档就是这个固定后继，无须扫描队列。

注意：完整队列不具备这个性质。例如队列 `E₁ I₂ E₃` 经过双人局和随后的单人局，会变成 `E₁ E₃ I₂`，已经不是原队列。

**定义宏操作**

先模拟队首的 I 人，直到队首是一名 E 人。

此时，将队列写成

```text
e₀ B₀ e₁ B₁ e₂ B₂ ... eₘ₋₁ Bₘ₋₁
```

其中 $e_i$ 是 E 人，$B_i$ 是一段有序的 I 人列表，可以为空。

定义一次宏操作：

1. 队首两名 E 人 $e_0,e_1$ 双人游玩；
2. 随后，所有仍位于队首的 I 人依次单人游玩，直到队首再次为 E 人。

第 1 步结束后，队首的 I 人恰好是原来的 $B_0$，接着是 $B_1$。所以这次宏操作的效果为：

- $e_0,e_1$ 各游玩 4 分钟；
- $B_0$、$B_1$ 中的每个人依次游玩 3 分钟；
- 将 $B_0$ 清空，将原来的 $B_0$ 与 $B_1$ 按顺序连接，放到 $e_1$ 后面；
- E 人队首向后移动两位。

也就是说，在固定的 E 人循环上，本次只做了

```text
B₀ ← 空
B₁ ← 原 B₀ + 原 B₁
```

其中 `+` 表示有序列表的连接。$m=2$ 时这一描述同样成立。

**准备阶段：执行 floor(m/2) 次宏操作**

令 $r=\lfloor m/2\rfloor$。

连续执行 $r$ 次宏操作。它们的 E 人队首依次为原来的

```text
e₀, e₂, e₄, ...
```

这些操作依次合并原来的相邻两段 I 人列表。因此，准备阶段只需要 $O(n)$ 局。

接下来根据 $m$ 的奇偶性分析。

**m 为偶数：成对的 E 人已经固定**

设 $m=2r$。

准备阶段结束后，所有偶数下标的 I 人列表都为空。队列可以写成

```text
E E H₀  E E H₁  ...  E E Hᵣ₋₁
```

这里每个 `E E` 都是固定的两名玩家，每个 $H_i$ 都是固定的有序 I 人列表。

一次宏操作恰好把一个整体 `E E Hᵢ` 从队首搬到队尾。

所以再执行 $r$ 次宏操作，**完整队列恢复原样**。可以取周期长度为

$$P=4r+3k=2m+3k.$$

一个周期中，每个人恰好游玩一次，因此你的周期贡献 $C$ 为：

- 你是 E 人：$C=4$；
- 你是 I 人：$C=3$。

**m 为奇数：E 人序列和 I 人块分别轮转**

设 $m=2r+1$。

准备阶段结束后，从新的队首重新编号 E 人，I 人列表呈现如下形态：

```text
H₀, 空, H₁, 空, ... , 空, Hᵣ
```

换成完整队列，就是

```text
a₀ H₀ a₁ a₂ H₁ a₃ a₄ H₂ ... a₂ᵣ₋₁ a₂ᵣ Hᵣ
```

此时，一次宏操作会让 $a_0,a_1$ 游玩，再让 $H_0$ 中的人依次游玩。由于 $a_1$ 后的列表为空，不会合并两个不同的 $H$ 块。

操作后仍然保持上述形态，并且：

- E 人的循环序列向左移动两位；
- $r+1$ 个有序 I 人块向左移动一位。

因此，可以执行

$$L=m(r+1)=\frac{m(m+1)}2$$

次宏操作作为一个周期：此时两种循环移位都回到了原位置，完整队列也恢复原样。

这里不要求找出最短周期；上述周期足够小且一定正确。即使某些 $H_i$ 为空，结论仍然成立。

这 $L$ 次宏操作中：

- 每名 E 人参加 $2L/m=m+1$ 局；
- 每个 I 人块被处理 $L/(r+1)=m$ 次，所以每名 I 人参加 $m$ 局。

于是周期总时长为

$$P=4L+3mk=m\bigl(2(m+1)+3k\bigr).$$

你的周期贡献为：

- 你是 E 人：$C=4(m+1)$；
- 你是 I 人：$C=3m$。

**跳过完整周期，再模拟剩余部分**

设准备阶段结束时，已经过去 $t$ 分钟，你已经游玩了 $v$ 分钟。

如果在准备阶段内已经到达 $y$，直接返回答案。否则计算

$$q=\left\lfloor\frac{y-t}{P}\right\rfloor.$$

跳过 $q$ 个周期：

- 时间增加 $qP$；
- 答案增加 $qC$；
- 队列保持不变。

剩余时间小于一个周期，继续逐局模拟即可。

每局开始于当前时间 $t$，完整时长为 $d$。实际计入的时长必须取

$$\Delta=\min(d,y-t).$$

若你参加这一局，答案增加 $\Delta$。这就正确处理了截止时刻位于局中的情况。

**怎样让一局模拟只花 O(1)**

使用数组实现带哨兵的双向链表，维护完整队列：

- 删除队首：$O(1)$；
- 按编号删除另一名 E 人：$O(1)$；
- 将参加者按原顺序插入队尾：$O(1)$。

另外，预处理每名 E 人的循环后继。前面已经证明，E 人的循环相对顺序不会改变，所以这个后继数组从始至终不需要修改。

不能每次扫描寻找搭档，否则下面的 $O(n^2)$ 局模拟可能退化为 $O(n^3)$。

**样例核对**

| 初始字符串 | 选择 E 的游玩时间 | 选择 I 的游玩时间 | 输出 |
| --- | ---: | ---: | --- |
| `E?`，$y=10$ | 10 | 4 | `E` |
| `I?`，$y=10$ | 4 | 4 | `Same` |
| `EI?`，$y=10$ | 7 | 3 | `E` |

**正确性证明**

下面证明固定一种类型选择时，算法算出的个人游玩时间正确。

**引理 1：E 人的循环相对顺序始终不变。**

单人局不会改变 E 人的相对顺序。双人局取出线性 E 人序列最前面的两人，并按原顺序放到最后，只是一次循环移位。因此结论成立，也说明固定循环后继始终给出了正确搭档。

**引理 2：宏操作等价于将当前两个相邻 I 人列表连接，并把 E 人队首前移两位。**

设队列开头为 $e_0B_0e_1B_1$。取出 $e_0,e_1$ 后，队首依次为 $B_0,B_1$ 中的所有 I 人；他们各自游玩一次后，下一名 E 人到达队首。返回队尾的顺序为 $e_0,e_1,B_0,B_1$，恰好对应清空 $B_0$、把连接列表放在 $e_1$ 后面。因此宏操作与真实规则完全一致。

**引理 3：准备阶段结束后，算法使用的周期一定使完整队列恢复原样。**

由引理 2，前 $r$ 次宏操作分别处理原来的下标对 $(0,1),(2,3),\ldots$。

- 若 $m=2r$，队列变成 $r$ 个固定的 `E E H` 整体。每次宏操作移动一个整体，执行 $r$ 次后队列恢复。
- 若 $m=2r+1$，I 人列表变为 $H_0,\varnothing,H_1,\varnothing,\ldots,H_r$。每次宏操作保持此形态，使 E 人循环移动两位、I 人块循环移动一位。执行 $m(r+1)$ 次后，两种顺序均恢复，所有 I 人块内部顺序又始终不变，所以完整队列恢复。

**引理 4：周期时长及个人贡献的计算正确。**

偶数情形，一个周期内每名 E 人、I 人分别游玩一次，总时长为 $2m+3k$。

奇数情形，一个周期有 $m(m+1)/2$ 次双人局；E 人循环顺序保证每名 E 人参加 $m+1$ 局。I 人块循环顺序保证每名 I 人参加 $m$ 局。因此总时长及个人贡献正是推导中的 $P,C$。

**定理：算法输出正确。**

$m\le1$ 时，所有人轮流单人游玩，等差周期公式显然准确。

$m\ge2$ 时，准备阶段逐局执行真实规则。由引理 3、4，跳过完整周期不会改变后续队列，并准确增加时间和个人贡献。剩余部分继续执行真实规则，每局只累计截止时刻之前的部分，因此得到的总游玩时间准确。

分别对选择 E、I 执行以上算法，再比较两个准确结果，即得到题目要求的输出。

**复杂度与实现细节**

**复杂度**

一次类型选择中：

- 初始化及准备阶段为 $O(n)$；
- 偶数情形，一个周期只有 $m/2+k=O(n)$ 局；
- 奇数情形，一个周期有 $m(m+1)/2+mk=O(n^2)$ 局。

跳过完整周期后，最多再模拟一个周期。因此，每组测试两种选择合计时间复杂度为 **$O(n^2)$**，空间复杂度为 **$O(n)$**。

所有测试的 $n$ 之和不超过 1000，所以总时间为 $O(\sum n^2)$，满足约束。

**实现注意事项**

1. **先处理 $m\le1$**，其余模拟中的 E 人局才能无条件按双人局处理。
2. 准备阶段必须执行完整宏操作，即双人局之后，还要处理所有队首 I 人，直到队首再次为 E 人。
3. 若在准备阶段达到截止时间，立即返回，不必强行完成准备阶段。
4. 双人局结束后，必须先加入原队首，再加入其搭档，顺序不能交换。
5. 链表应使用哨兵，这样两个人一起出队导致队列暂时为空的情况也能统一处理。
6. 时间、答案、周期乘积均使用 `long long`。被跳过的总时间不超过 $y$，个人贡献不超过总时间，所以相关乘积及累计值都不超过 $10^{18}$，不会溢出有符号 64 位整数。
7. $y=0$ 时答案为 0；$n=1$ 时两种选择都一直游玩；两种选择相等时输出大小写准确的 `Same`。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

using int64=ll;

int64 calculate(const string&s,int64 y) {
    const int n=static_cast<int>(s.size());
    const int m=static_cast<int>(count(s.begin(),s.end(),'E'));
    if(y==0) {
        return 0;
    }

    if(m<=1) {
        const int64 first=3LL*(n-1);
        if(y<=first) {
            return 0;
        }
        const int64 z=y-first;
        const int64 per=3LL*n;
        return 3LL*(z/per)+min(3LL,z%per);
    }

    // Players are 0..n-1; n is the linked-list sentinel.
    const int sentinel=n;
    vector<int>nxt(n+1),prv(n+1);
    for(int i=0;i<n;++i) {
        prv[i]=(i==0?sentinel:i-1);
        nxt[i]=i+1;
    }
    nxt[sentinel]=0;
    prv[sentinel]=n-1;

    vector<int>ext;
    for(int i=0;i<n;++i) {
        if(s[i]=='E') {
            ext.push_back(i);
        }
    }
    vector<int>ne(n,-1);
    for(int i=0;i<m;++i) {
        ne[ext[i]]=ext[(i+1)%m];
    }

    auto en=[&](int x) {
        nxt[prv[x]]=nxt[x];
        prv[nxt[x]]=prv[x];
    };
    auto an1=[&](int x) {
        const int last=prv[sentinel];
        nxt[last]=x;
        prv[x]=last;
        nxt[x]=sentinel;
        prv[sentinel]=x;
    };

    int64 now=0;
    int64 gained=0;

    // Execute one game, clipping its contribution at y.
    // Return false exactly when the time horizon has been reached.
    auto play=[&]() -> bool {
        if(now==y) {
            return false;
        }
        const int a=nxt[sentinel];
        int b=-1;
        int64 duration=3;
        if(s[a]=='E') {
            b=ne[a];
            duration=4;
        }

        const int64 used=min(duration,y-now);
        if(a==n-1 || b==n-1) {
            gained+=used;
        }
        now+=used;

        if(used==duration) {
            en(a);
            if(b!=-1) {
                en(b);
            }
            an1(a);
            if(b!=-1) {
                an1(b);
            }
        }
        return now<y;
    };

    // Reach a boundary at which an E player is at the front.
    while(s[nxt[sentinel]]=='I') {
        if(!play()) {
            return gained;
        }
    }

    // Warm up with floor(m/2) complete macro-operations.
    for(int i=0;i<m/2;++i) {
        if(!play()) {
            return gained;
        }
        while(s[nxt[sentinel]]=='I') {
            if(!play()) {
                return gained;
            }
        }
    }

    const int64 k=n-m;
    int64 per,personal;
    if(m%2==0) {
        per=2LL*m+3LL*k;
        personal=(s[n-1]=='E'?4LL:3LL);
    }
    else {
        per=1LL*m*(2LL*(m+1)+3LL*k);
        personal=(s[n-1]=='E'?4LL*(m+1):3LL*m);
    }

    const int64 rep=(y-now)/per;
    now+=rep*per;
    gained+=rep*personal;

    while(now<y) {
        play();
    }
    return gained;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        int64 y;
        string s;
        scanf("%d%lld",&n,&y),read(s);

        s.back()='E';
        const int64 et=calculate(s,y);
        s.back()='I';
        const int64 it=calculate(s,y);

        if(et>it) {
            printf("E\n");
        }
        else if(et<it) {
            printf("I\n");
        }
        else {
            printf("Same\n");
        }
    }
    return 0;
}
```
