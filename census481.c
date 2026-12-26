#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int cmp(const void*A,const void*B){u64 a=*(u64*)A,b=*(u64*)B;return (a>b)-(a<b);}
// first depth with repeat, cap D; -1 if none up to D
int first_repeat(int a[3],int b[3],int D,u64*vals){
  vals[0]=1; long n=1;
  static u64 nxt[600000];
  for(int d=1;d<=D;d++){
    long m=0;
    for(long i=0;i<n;i++) for(int j=0;j<3;j++) nxt[m++]=(u64)a[j]*vals[i]+b[j];
    qsort(nxt,m,sizeof(u64),cmp);
    for(long i=1;i<m;i++) if(nxt[i]==nxt[i-1]) return d;
    memcpy(vals,nxt,m*sizeof(u64)); n=m;
  }
  return -1;
}
int main(int argc,char**argv){
  int Amax=atoi(argv[1]),Bmax=atoi(argv[2]),D=atoi(argv[3]);
  static u64 vals[600000];
  long dist[32]={0}; long total=0; int best=0;
  for(int a0=2;a0<=Amax;a0++)for(int a1=a0;a1<=Amax;a1++)for(int a2=a1;a2<=Amax;a2++){
    // sum 1/a >1  <=> a1*a2+a0*a2+a0*a1 > a0*a1*a2
    if(a1*a2+a0*a2+a0*a1<=a0*a1*a2) continue;
    int a[3]={a0,a1,a2};
    for(int b0=1;b0<=Bmax;b0++)for(int b1=1;b1<=Bmax;b1++)for(int b2=1;b2<=Bmax;b2++){
      int b[3]={b0,b1,b2}; int d=first_repeat(a,b,D,vals); total++;
      if(d<0){printf("NONE a=%d,%d,%d b=%d,%d,%d\n",a0,a1,a2,b0,b1,b2);dist[0]++;}
      else {dist[d]++; if(d>best)best=d; if(d>=13)printf("d=%d a=%d,%d,%d b=%d,%d,%d\n",d,a0,a1,a2,b0,b1,b2);}
    }
  }
  printf("total=%ld best=%d dist:",total,best);
  for(int d=0;d<=D;d++) if(dist[d])printf(" %d:%ld",d,dist[d]);
  printf("\n"); return 0;
}
