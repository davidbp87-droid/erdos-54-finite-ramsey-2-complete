#include <stdio.h>
#include <stdint.h>
#include <string.h>
// cover(A): largest M such that every 2-colouring has monochromatic subset sums covering [1,M]
// subset sums capped at 63 (we only need values <= 48 here)
static int cover(const int*A,int n){
 int worst=1000;
 for(long mask=0;mask<(1L<<(n-1));mask++){
   uint64_t s[2]={1,1};
   for(int i=0;i<n;i++){int c=i==0?0:((mask>>(i-1))&1); s[c]|=(s[c]<<A[i]);}
   uint64_t u=s[0]|s[1]; int m=0; while(m<63&&((u>>(m+1))&1))m++;
   if(m<worst)worst=m;
 }
 return worst;
}
static int A[20];
static void search(int M,int k,int start,int depth,int*best,int*bestA,long*cnt){
 if(depth==k){(*cnt)++;int c=cover(A,k);if(c>*best){*best=c;memcpy(bestA,A,k*sizeof(int));}return;}
 for(int a=start;a<=M;a++){A[depth]=a;search(M,k,a+1,depth+1,best,bestA,cnt);}
}
int main(){
 int wit14[]={1,2,3,4,5,6,7,8,9,10,11,12,13,16};
 int wit15[]={1,2,3,4,5,6,7,8,9,10,11,12,14,17,18};
 int neg1[]={1,2,3,4}, neg2[]={1,2,3,4,5,6,7,8,9,10}, neg3[]={2,3,4};
 printf("wit14 cover=%d (expect 41)\n",cover(wit14,14));
 printf("wit15 cover=%d (expect >=47)\n",cover(wit15,15));
 printf("neg covers=%d %d %d (expect 4 10 0)\n",cover(neg1,4),cover(neg2,10),cover(neg3,3));
 if(cover(wit14,14)!=41||cover(wit15,15)<47||cover(neg1,4)!=4||cover(neg2,10)!=10||cover(neg3,3)!=0){printf("FAIL controls\n");return 1;}
 // Any A covering M>=11 contains 1..11: A cap [1,11] covers 11 (larger elements
 // cannot occur in subset sums <=11) and a2(11)=11 (brute force, verify_independent.py),
 // so |A cap [1,11]|>=11, i.e. equality. Elements >M are useless for covering M.
 // Hence exhaustive search over supersets of [1..11] inside [1..M] is complete.
 struct{int M,k,expect_max;} th[]={{22,11,21},{27,12,26},{35,13,34},{42,14,41}};
 for(int t=0;t<4;t++){
   int M=th[t].M,k=th[t].k,best=-1,bestA[20];long cnt=0;
   for(int i=0;i<11;i++)A[i]=i+1;
   search(M,k,12,11,&best,bestA,&cnt);
   printf("threshold M=%d k=%d candidates=%ld maxcover=%d bestA=[",M,k,cnt,best);
   for(int i=0;i<k;i++)printf("%d%s",bestA[i],i+1<k?",":"");
   printf("] expect maxcover=%d\n",th[t].expect_max);
   if(best!=th[t].expect_max){printf("FAIL threshold\n");return 1;}
 }
 printf("EXHAUSTIVE54 PASS\n");return 0;
}
