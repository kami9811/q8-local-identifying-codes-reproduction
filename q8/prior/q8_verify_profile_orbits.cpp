// Verify a proposed orbit transversal exhausts all seeded folded profiles.
// For each representative we explicitly traverse its labelled orbit with 13 generators.
#include <array>
#include <unordered_set>
#include <vector>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
using U=uint64_t;using P=std::array<U,5>;
struct Hash{size_t operator()(P const&a)const{U h=0;for(U x:a)h^=x+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2);return h;}};
int main(int argc,char**argv){
 int K=atoi(argv[1]);if(K>5 || K<1)return 1;FILE*f=fopen(argv[2],"r"),*r=fopen(argv[3],"r");if(!f||!r)return 1;
 std::array<int,128>index;int next=0;for(int x=0;x<128;x++)if(__builtin_parity(x))index[x]=next++;
 U tab[13][8][256]={};for(int g=0;g<13;g++)for(int x=0;x<128;x++)if(__builtin_parity(x)){
  int y=x;if(g<6)y^=1|(2<<g);else{int j=g-6;if(((y>>j)^(y>>(j+1)))&1)y^=3<<j;}
  y=std::min(y,255-y);int i=index[x],z=index[y];for(int b=0;b<256;b++)if(b&(1<<(i%8)))tab[g][i/8][b]|=U(1)<<z;
 }
 std::unordered_set<P,Hash>S,reps;P a{};unsigned long long n,expected,grand=0;std::vector<std::pair<P,U>> order;
 while(fscanf(f,"%llx",&n)==1){a[0]=n;for(int j=1;j<K;j++){if(fscanf(f,"%llx",&n)!=1)return 2;a[j]=n;}S.insert(a);}
 while(fscanf(r,"%llx",&n)==1){a[0]=n;for(int j=1;j<K;j++){if(fscanf(r,"%llx",&n)!=1)return 2;a[j]=n;}if(fscanf(r,"%llu",&expected)!=1)return 3;
  if(!S.count(a)||!reps.insert(a).second)return 4;order.emplace_back(a,expected);}
 for(auto &item:order){std::unordered_set<P,Hash> visited;auto root=item.first;visited.reserve(item.second);visited.insert(root);S.erase(root);
  std::vector<P> stack={root};while(!stack.empty()){P p=stack.back();stack.pop_back();
   for(int g=0;g<13;g++){P t{};for(int j=0;j<K;j++){U v=p[j];for(int b=0;b<8;b++,v>>=8)t[j]|=tab[g][b][v&255];}
    if(visited.insert(t).second){if(reps.count(t))return 5;S.erase(t);stack.push_back(t);}}
  }if(visited.size()!=item.second)return 6;grand+=visited.size();
 }
 if(!S.empty())return 7;printf("k %d verified orbits %zu label count %llu\n",K,order.size(),grand);
}
