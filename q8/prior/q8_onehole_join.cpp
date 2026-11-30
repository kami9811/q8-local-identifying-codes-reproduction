// A full even open cover E and a one-hole odd cover O are compatible iff they
// have no common private edge, once the unique uncovered site is redundant in E.
#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <array>
#include <cassert>
using namespace std;using U=uint64_t;using A=array<int,8>;
int main(int argc,char**argv){
 if(argc!=3)return 2;
 FILE *f=fopen(argv[1],"r"),*o=fopen(argv[2],"r");if(!f||!o)return 3;vector<vector<int>> E[22],O;
 int k,a;while(fscanf(f,"%d",&k)==1){vector<int> q(k);for(auto &v:q)if(fscanf(f,"%d",&v)!=1)return 2;E[k].push_back(q);}
 while(fscanf(o,"%d",&k)==1){vector<int> q(k);for(auto&v:q)if(fscanf(o,"%d",&v)!=1)return 2;O.push_back(q);}
 for(int n:{19,20}){auto&family=E[40-n];int nwords=(family.size()+63)/64;
 vector<vector<U>> allowed(1024,vector<U>(nwords,~U(0)));for(int idx=0;idx<family.size();idx++){
   auto &e=family[idx];for(int y=0;y<256;y++)if(__builtin_parity((unsigned)y)){
     int x=-1,c=0;for(int v:e)if(__builtin_popcount((unsigned)(y^v))==1){x=v;c++;}assert(c);
     if(c==1){assert(x);int ed=(x/2)*8+__builtin_ctz(y^x);
       allowed[ed][idx/64]&=~(U(1)<<(idx%64));}}}
 unsigned long long hits=0,instances=0;
 for(auto set:O)if(set.size()==n){
   int hole=-1;for(int i=0;i<256;i++)if(__builtin_parity((unsigned)i)){
       int q=0;for(int v:set)q+=__builtin_popcount((unsigned)(i^v))==1;
       if(!q){assert(hole<0);hole=i;}}assert(hole!=-1);
   for(int &v:set)v^=hole;bool in[256]{};for(int v:set)in[v]=true;
   vector<pair<int,int>> edges;for(int x=2;x<256;x++)if(!__builtin_parity((unsigned)x)){
     int j=-1,d=0;for(int i=0;i<8;i++)if(in[x^(1<<i)]){d++;j=i;}assert(d>0);
     if(d==1)edges.push_back({x,j});}
   A p={0,1,2,3,4,5,6,7};do{int map[256]={};for(int i=0;i<8;i++)for(int x=0;x<(1<<i);x++)map[x+(1<<i)]=map[x]|(1<<p[i]);
     vector<int> eix;for(auto [x,i]:edges)eix.push_back(8*(map[x]/2)+p[i]);instances++;
     for(int h=0;h<nwords;h++){U active=~U(0);if(h==nwords-1 && family.size()%64)active=(U(1)<<(family.size()%64))-1;
       for(auto e:eix){active&=allowed[e][h];if(!active)break;}
       for(U word=active;word;word&=word-1){hits++;if(hits<=10){printf("hit");for(int x:family[h*64+__builtin_ctzll(word)])printf(" %d",x);for(int x:set)printf(" %d",map[x]);puts("");}}
     }
   }while(next_permutation(p.begin(),p.end()));}
 printf("one-hole size %d checked %llu permutations against %zu rooted full covers, compatible %llu\n",n,instances,family.size(),hits);fflush(stdout);
 }
}
