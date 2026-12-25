#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
// Squarefree census: count, sum of squared gaps (gaps ending <=N), max gap, at decades.
int main(int argc,char**argv){
 long long N=atoll(argv[1]); int SEG=1<<22;
 int lim=sqrt((double)N)+1; char*comp=calloc(lim+1,1); int primes[100000],np=0;
 for(int i=2;i<=lim;i++) if(!comp[i]){primes[np++]=i; if((long long)i*i<=lim) for(int j=i*i;j<=lim;j+=i)comp[j]=1;}
 int MOD=44100; unsigned char*pat=malloc(MOD); memset(pat,1,MOD);
 int small[]={2,3,5,7}; for(int k=0;k<4;k++){int s=small[k]*small[k]; for(int m=0;m<MOD;m+=s)pat[m]=0;}
 unsigned char*seg=malloc(SEG);
 long long cnt=0,last=0; __int128 sumsq=0; int maxgap=0; long long maxat=0;
 long long nextdec=10;
 printf("N,count,sumsq_gaps_ending_le_N,ratio,maxgap,maxgap_after\n");
 for(long long lo=1;lo<=N;lo+=SEG){
   int sz=(N-lo+1<SEG?N-lo+1:SEG);
   int off=lo%MOD; int first=MOD-off; if(first>sz)first=sz;
   memcpy(seg,pat+off,first);
   for(int done=first;done<sz;){int chunk=MOD; if(chunk>sz-done)chunk=sz-done; memcpy(seg+done,pat,chunk); done+=chunk;}
   for(int k=4;k<np;k++){ long long s=1LL*primes[k]*primes[k];
     long long start=(lo+s-1)/s*s; for(long long m=start;m<lo+sz;m+=s) seg[m-lo]=0; }
   for(int i=0;i<sz;i++){
     long long n=lo+i;
     while(nextdec<n && nextdec<=N){ // report decade < n: sumsq over gaps ending <=nextdec (last gap may end >decade? handled below)
       nextdec*=10; }
     if(seg[i]){ cnt++; if(last){long long g=n-last; sumsq+=(__int128)g*g; if(g>maxgap){maxgap=g;maxat=last;}} last=n;
       if(n==nextdec){} }
     if(n==nextdec){
       char buf[64];int pos=63;buf[pos]=0;__int128 v=sumsq;if(!v)buf[--pos]='0';while(v){buf[--pos]='0'+v%10;v/=10;}
       printf("%lld,%lld,%s,%.12f,%d,%lld\n",n,cnt,buf+pos,(double)sumsq/(double)n,maxgap,maxat); fflush(stdout);
       nextdec*=10;
     }
   }
 }
 return 0;}
