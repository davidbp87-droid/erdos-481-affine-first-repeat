#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int cmp(const void*A,const void*B){u64 a=*(u64*)A,b=*(u64*)B;return (a>b)-(a<b);}
int main(){
 int a[3]={2,2,13};
 int bs[][3]={{1,14,16},{14,1,16}};
 // generate pattern families from 16-box NONE list
 int list[200][3]; int nl=0;
 for(int i=0;i<2;i++){memcpy(list[nl],bs[i],sizeof bs[i]);nl++;}
 int xs[]={1,2,3,5,6,7,8,9,10,12,13,14,15,16};
 int xs2[]={1,2,3,4,6,7,8,9,11,12,13,14,15,16};
 for(unsigned i=0;i<sizeof(xs)/sizeof(int);i++){int b[3]={2,15,xs[i]};memcpy(list[nl++],b,sizeof b);}
 for(unsigned i=0;i<sizeof(xs2)/sizeof(int);i++){int b[3]={3,16,xs2[i]};memcpy(list[nl++],b,sizeof b);}
 for(unsigned i=0;i<sizeof(xs)/sizeof(int);i++){int b[3]={15,2,xs[i]};memcpy(list[nl++],b,sizeof b);}
 for(unsigned i=0;i<sizeof(xs2)/sizeof(int);i++){int b[3]={16,3,xs2[i]};memcpy(list[nl++],b,sizeof b);}
 printf("families=%d\n",nl);
 u64 *vals=malloc(5000000*sizeof(u64)),*nxt=malloc(5000000*sizeof(u64));
 for(int f=0;f<nl;f++){
   int*b=list[f]; vals[0]=1; long n=1; int found=-1;
   for(int d=1;d<=14;d++){
     long m=0;
     for(long i=0;i<n;i++)for(int j=0;j<3;j++)nxt[m++]=(u64)a[j]*vals[i]+b[j];
     qsort(nxt,m,sizeof(u64),cmp);
     for(long i=1;i<m;i++)if(nxt[i]==nxt[i-1]){found=d;break;}
     if(found>0)break;
     memcpy(vals,nxt,m*sizeof(u64));n=m;
   }
   printf("b=%d,%d,%d depth=%d\n",b[0],b[1],b[2],found); fflush(stdout);
 }
 return 0;
}
