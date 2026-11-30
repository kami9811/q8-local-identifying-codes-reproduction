#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;using U=uint64_t;
U B[64];int k,d;vector<int> points;
void emit(U X,U Y){printf("%016llx %016llx\n",(unsigned long long)X,(unsigned long long)Y);}
void gen(int begin,int left,U X,U Y){
 if(!left){if(__builtin_popcountll(Y)>=k&&__builtin_popcountll(Y)+k<=16)emit(X,Y);return;}
 for(int i=begin;i<=64-left;i++){if(__builtin_popcount(i)<d)continue;bool ok=true;for(int t:points)if(__builtin_popcount(t^i)<d){ok=false;break;}
 if(!ok)continue;points.push_back(i);gen(i+1,left-1,X|(U(1)<<i),Y^B[i]);points.pop_back();}}
int main(){for(int i=0;i<64;i++){B[i]=U(1)<<i;for(int j=0;j<6;j++)B[i]|=U(1)<<(i^(1<<j));}
 emit(1,B[0]);for(k=2;k<=8;k++)for(d=1;d<=6;d++){int second=(1<<d)-1;points={0,second};
 gen(1,k-2,1|(U(1)<<second),B[0]^B[second]);}}
