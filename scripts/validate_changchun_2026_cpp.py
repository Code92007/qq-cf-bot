"""Check the compiled 2026 Changchun solutions against independent small oracles.

Usage: python3 scripts/validate_changchun_2026_cpp.py /path/to/compiled/binaries
"""
import sys,itertools,random,subprocess,json,hashlib,heapq,select
from pathlib import Path
from collections import Counter
from functools import lru_cache
from fractions import Fraction as Q
import validate_changchun_editorials as ref
R=random.Random(4582);bins=Path(sys.argv[1]);report={};root=Path(__file__).resolve().parents[1]
def line(a):return ' '.join(map(str,a))
def run(letter,data):return subprocess.run([str(bins/letter)],input=data,text=True,capture_output=True,check=True,timeout=30).stdout
def save(letter,cases):
 report[letter]={'passed':True,'cases':cases,'sha256':hashlib.sha256((root/f'solutions/ccpc_changchun_2026/{letter}.cpp').read_bytes()).hexdigest()};print(letter,cases,'PASS',flush=True)
def batch(letter,cases,expected):
 got=run(letter,str(len(cases))+'\n'+'\n'.join(cases)+'\n').split();assert got==[str(x) for x in expected],(letter,next(((i,a,b) for i,(a,b) in enumerate(zip(got,expected)) if a!=str(b)),(got,expected)));save(letter,len(cases))
count=0
for n,m in [(1,4),(2,3),(3,2)]:
 paths=[tuple(i*m+j for i,j in zip(rows,range(l,r+1))) for l in range(m) for r in range(l,m) for rows in itertools.combinations_with_replacement(range(n),r-l+1)]
 @lru_cache(None)
 def brute(a):return 0 if not any(a) else 1+min(brute(tuple(x-(i in p) for i,x in enumerate(a))) for p in paths if all(a[i] for i in p))
 for a in itertools.product(range(2),repeat=n*m):
  assert int(run('A',f'{n} {m}\n'+line(a)+'\n'))==brute(a);count+=1
save('A',count)
for z in range(200):
 W=R.randint(1,3);H=R.randint(W+1,7);slots=R.randint(1,5);K=R.randint(2,H);parents=[0]+[R.randrange(i) for i in range(1,W+1)];weights=[0]
 for i in range(1,W+1):weights.append(weights[parents[i]]+R.randint(0,10))
 parents += list(range(1,W+1))+[R.randrange(W+1) for _ in range(H-W)]
 options=[R.sample(range(slots),R.randint(1,slots)) for _ in range(H)]
 def lca(a,b):
  ancestors=set()
  while a:ancestors.add(a);a=parents[a]
  while b and b not in ancestors:b=parents[b]
  return b
 def matching(chosen,used=0):
  if not chosen:return True
  return any(not(used>>t&1) and matching(chosen[1:],used|1<<t) for t in options[chosen[0]])
 costs=[sum(weights[lca(W+1+i,W+1+j)] for i,j in itertools.combinations(chosen,2)) for chosen in itertools.combinations(range(H),K) if matching(chosen)]
 expected=min(costs,default=-1)
 data=line([1,slots,W,H,K])+'\n'+line(parents[1:])+'\n'+line(weights[1:])+'\n'+'\n'.join(str(len(o))+' '+line(x for t in o for x in (1,t+1)) for o in options)+'\n'
 assert int(run('B',data))==expected,(data,expected)
save('B',200)
cases=[];answers=[]
for z in range(300):
 n=R.randint(2,12);k=R.randint(2,n);a=[R.randint(1,k+3) for _ in range(n)];cases.append(f'{n} {k}\n'+line(a));answers.append(min(sum(x!=(start+i)%k+1 for i,x in enumerate(a)) for start in range(k)))
batch('C',cases,answers)
# Feed one interaction at a time and verify both legal child branches by their
# independently enumerated reachable sets.
count=0
for initial in [(0,1,7),(2,7,12),(0,2,10),(0,6,15),(10**9,10**9+2,10**9+11)]:
 levels=[set(initial)]
 while True:
  s=levels[-1];next_set=s|{(a+b)//2 for a in s for b in s if (a+b)%2==0}
  if next_set==s:break
  levels.append(next_set)
 targets=list(range(initial[0],initial[2]+2))*3
 p=subprocess.Popen([str(bins/'D')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,bufsize=0)
 def send(s):p.stdin.write((s+'\n').encode());p.stdin.flush()
 def receive():
  assert select.select([p.stdout],[],[],3)[0], 'D did not flush its output'
  s=p.stdout.readline();assert s,'D exited before finishing';return list(map(int,s.split()))
 send(line(initial));send(str(len(targets)))
 for target in targets:
  send(str(target));got=receive();k=next((i for i,s in enumerate(levels) if target in s),-1);assert got==[k],(initial,target,got,k)
  current=target
  for level in range(k-1,-1,-1):
   pair=receive();assert len(pair)==2 and sum(pair)==2*current and set(pair)<=levels[level],(initial,target,pair,level)
   if level:current=R.choice(pair);send(str(current))
  count+=1
 p.stdin.close();assert p.wait(timeout=3)==0
save('D',count)
cases=[];counts=[]
for n in range(8,31):
 for a in range(n):
  for b in range(n-a):cases.append(line([n,a,b,n-1-a-b]));counts.append((n,a,b,n-1-a-b))
tokens=iter(map(int,run('E',str(len(cases))+'\n'+'\n'.join(cases)+'\n').split()))
for n,a,b,c in counts:
 first=next(tokens)
 if not a+c:assert first==-1;continue
 edges=[(first,next(tokens))]+[(next(tokens),next(tokens)) for _ in range(n-2)];order=[next(tokens) for _ in range(n)];assert sorted(order)==list(range(1,n+1));dist=ref.tree_distances(edges,n);observed=Counter(dist[u][v] for u,v in zip(order,order[1:]));assert [observed[i] for i in (1,2,3)]==[a,b,c] and set(observed)<={1,2,3},((n,a,b,c),edges,order,observed)
save('E',len(cases))
cases=[];answers=[]
for n in range(2,8):
 signatures=Counter(tuple(ref.deletion_times(p)) for p in itertools.permutations(range(n)))
 for z in range(35):
  a=list(R.choice(list(signatures)))
  for i in range(n):
   if R.randrange(3)==0:a[i]=-1
   elif R.randrange(12)==0:a[i]=R.randint(0,n)
  cases.append(str(n)+'\n'+line(a));answers.append(sum(c for times,c in signatures.items() if all(x<0 or x==y for x,y in zip(a,times))))
batch('F',cases,answers)
cases=[];answers=[]
for z in range(300):
 n=R.randint(1,8);intervals=[(l,r) for l in range(n) for r in range(l,n)];R.shuffle(intervals);intervals=intervals[:R.randint(1,min(8,len(intervals)))];m=len(intervals);a=R.randrange(1<<n);b=R.randrange(1<<n);masks=[((1<<(r-l+1))-1)<<l for l,r in intervals];answer=''
 for skip in range(m):
  reachable={0}
  for i,mask in enumerate(masks):
   if i!=skip:reachable|={x^mask for x in list(reachable)}
  answer+=str(int(a^b in reachable))
 cases.append(f'{n} {m}\n'+''.join(str(a>>i&1) for i in range(n))+'\n'+''.join(str(b>>i&1) for i in range(n))+'\n'+'\n'.join(f'{l+1} {r+1}' for l,r in intervals));answers.append(answer)
batch('G',cases,answers)
count=0;MOD=998244353
for n in range(1,9):
 states=list(ref.partitions(n));ids={s:i for i,s in enumerate(states)};mat=[[Q(int(i==j)) for j in range(len(states))] for i in range(len(states))]
 for i,s in enumerate(states):
  if len(s)==1:continue
  den=sum(x*y for j,x in enumerate(s) for l,y in enumerate(s) if j!=l)
  for j in range(len(s)):
   for l in range(len(s)):
    if j==l:continue
    t=list(s);t[j]-=1;t[l]+=1;t=tuple(sorted(x for x in t if x));mat[i][ids[t]]-=Q(s[j]*s[l],den)
 first=ref.gaussian(mat,[int(len(s)>1) for s in states]);second=ref.gaussian(mat,[2*first[i]-1 if len(s)>1 else 0 for i,s in enumerate(states)])
 for i,s in enumerate(states):
  variance=second[i]-first[i]**2;expected=variance.numerator*pow(variance.denominator,-1,MOD)%MOD;assert int(run('H',f'{n} {len(s)}\n'+line(s)+'\n'))==expected;count+=1
save('H',count)
strings=[''.join(s) for n in range(1,13) for s in itertools.product('01',repeat=n)];out=run('I',f'{len(strings)} 1\n'+''.join(f'{len(s)}\n{s}\n' for s in strings)).split();assert len(out)==2*len(strings);encoded=[]
for i,s in enumerate(strings):
 m=int(out[2*i]);q=out[2*i+1];assert len(q)==m and m<=3*len(s)//2 and '000' not in q and '111' not in q;encoded.append((q,s))
R.shuffle(encoded);out=run('I',f'{len(strings)} 2\n'+''.join(f'{len(q)}\n{q}\n' for q,s in encoded)).split();assert len(out)==2*len(strings)
for i,(q,s) in enumerate(encoded):assert out[2*i:2*i+2]==[str(len(s)),s]
save('I',len(strings))
cases=[];answers=[]
for z in range(300):
 n=R.randint(1,3);rules=[(R.randrange(n),R.randrange(n),R.randrange(4)) for _ in range(R.randrange(8))];expected=min((sum(a) for a in itertools.product(range(4),repeat=n) if all(a[x]&a[y]==v for x,y,v in rules)),default=-1)
 cases.append(f'{n} {len(rules)} 2\n'+'\n'.join(f'{x+1} {y+1} {v}' for x,y,v in rules));answers.append(expected)
batch('J',cases,answers)
for z in range(200):
 n=R.randint(1,12);m=R.randint(1,20);ops=[(R.randrange(2),R.randint(1,n)) for _ in range(m)];queries=[(R.randrange(m),R.randrange(m)) for _ in range(30)];queries=[(min(l,r),max(l,r)) for l,r in queries];expected=[]
 for l,r in queries:
  a=[0]*n
  for i in range(l,r+1):
   t,x=ops[i]
   for j in (range(x) if t==0 else range(x-1,n)):a[j]=i+1
  expected.append(len(set(a)-{0}))
 data=f'{n} {m} {len(queries)}\n'+'\n'.join(line(x) for x in ops)+'\n'+'\n'.join(f'{l+1} {r+1}' for l,r in queries)+'\n';assert list(map(int,run('K',data).split()))==expected
save('K',200)
strings=[''.join(s) for n in range(1,12) for s in itertools.product('01',repeat=n)];batch('L',strings,[ref.story_oracle(s) for s in strings])
for z in range(200):
 n=R.randint(1,12);M=R.randint(2,12);a=[R.randint(0,M) for _ in range(n)];expected=0
 for l in range(n):
  for r in range(l+1,n):
   for d in range(2,M+1):
    s=[v%d for v in a[l:r+1]];expected+=s==s[::-1]
 assert int(run('M',f'{n} {M}\n'+line(a)+'\n'))==expected
save('M',200)
print(json.dumps(report,indent=2))
