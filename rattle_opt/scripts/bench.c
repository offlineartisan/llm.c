#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
void attention_backward(float*,float*,float*,float*,float*,float*,int,int,int,int);
static float val(void){return (float)rand()/RAND_MAX-0.5f;}
int main(int argc,char**argv){
 int T=atoi(argv[1]),C=128,H=2,B=1,n=T*C,m=H*T*T;
 float *x=calloc(3*n,sizeof(float)),*g=calloc(n,sizeof(float)),*p=calloc(m,sizeof(float));
 float *dx=calloc(3*n,sizeof(float)),*da=calloc(m,sizeof(float)),*dp=calloc(m,sizeof(float));
 srand(756);
 for(int i=0;i<3*n;i++)x[i]=val();
 for(int i=0;i<n;i++)g[i]=val();
 for(int h=0;h<H;h++)for(int i=0;i<T;i++){
   float *q=p+(h*T+i)*T,s=0;
   for(int j=0;j<=i;j++){q[j]=expf(4*val());s+=q[j];}
   for(int j=0;j<=i;j++)q[j]/=s;
 }
 int reps=argc>2?1:1+3000000/(T*T);
 double t=0;
 for(int r=0;r<reps;r++){
   memset(dx,0,3*n*sizeof(float));memset(da,0,m*sizeof(float));memset(dp,0,m*sizeof(float));
   if(argc>2)for(int j=0;j<m;j++){da[j]=val();dp[j]=val();}
   clock_t start=clock();
   attention_backward(dx,dp,da,g,x,p,B,T,C,H);
   t+=(double)(clock()-start)/CLOCKS_PER_SEC;
 }
 if(argc>2){fwrite(dx,sizeof(float),3*n,stdout);fwrite(dp,sizeof(float),m,stdout);fwrite(da,sizeof(float),m,stdout);}
 else printf("%.6f\n",1e3*t/reps);
 free(x);free(g);free(p);free(dx);free(da);free(dp);
}
