#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using U=uint64_t;using namespace std;
U B[64],d0;int k,t,threshold;
int f(U X,U Y){
 U s[2]{},c[2]{};U v[2]{X,Y};
 for(int h=0;h<2;h++)for(U a=v[h];a;a&=a-1){int i=__builtin_ctzll(a);U e=U(1)<<i;
 c[h]|=s[h]&B[i];s[h]|=B[i];c[1-h]|=s[1-h]&e;s[1-h]|=e;}
 return __builtin_popcountll(c[0])+__builtin_popcountll(c[1]);
}
void gen(int next,int left,U X,U Y){
 if(!left){if(__builtin_popcountll(Y)==t-k&&f(X,Y)>=threshold)printf("%016llx %016llx\n",(unsigned long long)X,(unsigned long long)Y);return;}
 for(int i=next;i<=64-left;i++)gen(i+1,left-1,X|(U(1)<<i),Y^B[i]);
}
int main(int argc,char**argv){t=atoi(argv[1]);threshold=atoi(argv[2]);for(int i=0;i<64;i++){B[i]=U(1)<<i;for(int j=0;j<6;j++)B[i]|=U(1)<<(i^(1<<j));}
 unsigned long long x,y;while(scanf("%llx %llx",&x,&y)==2){if(__builtin_popcountll(x)+__builtin_popcountll(y)>8*t-2*threshold)continue;
 for(int z=0;z<2;z++){if(z&&x==y)continue;d0=z?y:x;for(k=0;2*k<=t;k++)gen(0,k,0,d0);}
 }
}
