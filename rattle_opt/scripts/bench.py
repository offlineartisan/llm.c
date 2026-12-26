import array,math,os,statistics,subprocess
for n in [1,7,64,128,256,512,1024]:
 def call(k,*args):return subprocess.check_output(['taskset','-c',os.getenv('CPU','7'),'./'+['base','opt'][k],str(n),*args])
 x,y=[array.array('f',call(k,'dump')) for k in range(2)]
 assert len(x)==len(y)==384*n+4*n*n
 err=max(abs(a-b) for a,b in zip(x,y))
 assert all(math.isfinite(v) for v in x+y) and err<0.0001
 print(n,'max abs',err,flush=True)
 if n<64:continue
 d=[[],[]]
 for j in range(8):
  for k in [j%2,1-j%2]:d[k].append(float(call(k)))
 a,b=map(statistics.median,d)
 print(n,a,b,a/b,flush=True)
