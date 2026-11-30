// Every 16-word half with <=7 holes contains a packing of size >=13.
// Starting from a maximal packing, each additional word overlaps an already
// present ball in at least two sites, and the total overlap is exactly #holes.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
extern "C" int canonical(int,int,const int*,int*,long long*);
using U=__uint128_t;
int pop(U a){return __builtin_popcountll(uint64_t(a))+__builtin_popcountll(uint64_t(a>>64));}
int first(U a){return uint64_t(a)?__builtin_ctzll(uint64_t(a)):64+__builtin_ctzll(uint64_t(a>>64));}
U b(int x){return U(1)<<x;}
int even(int i){return 2*i+__builtin_parity((unsigned)i);}
U N[128],H[240];int idx=0,target=16,lower=3,upper=7;unsigned long long tested=0,small=0;
unsigned long long byHoles[17]{};
using Set=std::array<unsigned char,16>;
std::map<Set,long long> newlevel;
std::ofstream out;
void store(const int* words,int k){
 int canon[16];long long aut;if(canonical(8,k,words,canon,&aut)||5160960%aut)std::abort();
 Set key{};int shift=__builtin_parity((unsigned)canon[0]);
 for(int j=0;j<k;++j)key[j]=canon[j]^shift;
 std::sort(key.begin(),key.begin()+k);
 if(auto i=newlevel.find(key);i!=newlevel.end()){if(i->second!=aut)std::abort();}
 else newlevel[key]=aut;
}
void evaluate(U P,U T){
 ++small;int t=pop(T);++byHoles[t];if(t<lower||t>upper)return;
 U one=0,two=0;
 for(int x=0;x<128;++x){
   U f=N[x]&T;
   if(pop(f)>=2)continue;
   U good=0,ng=N[x];
   while(ng){int y=first(ng);ng&=ng-1;if(N[y]&P&~b(x))good|=b(y);}
   if(f&good)continue;
   one|=b(x);
   if(!f&&!good)two|=b(x);
 }
 for(U h:H)if(t+pop(h&one)+pop(h&two)>40-target)return;
 out<<idx++<<" "<<target<<" 0 "<<t;
 for(U v=P;v;v&=v-1)out<<" "<<even(first(v));
 for(U v=T;v;v&=v-1)out<<" "<<(even(first(v))^1);
 out<<"\n";
}
void extend(U P,U covered,int size,U possibles){
 if(size==target){++tested;evaluate(P,~covered);return;}
 while(possibles){int i=first(possibles);possibles&=possibles-1;
    U enlarged=covered|N[i];int acquired=8*(size+1)-pop(enlarged);
    if(acquired+2*(target-size-1)<=8*(target-16)+upper)extend(P|b(i),enlarged,size+1,possibles);
 }
}
int main(int argc,char**argv){
 if(argc!=4&&argc!=6)return 2;
 target=std::atoi(argv[3]);if(target<15||target>18)return 2;
 if(argc==6){lower=std::atoi(argv[4]);upper=std::atoi(argv[5]);}
 if(lower<0||upper>16||lower>upper)return 2;
 for(int i=0;i<128;++i)for(int j=0;j<8;++j)N[i]|=b((even(i)^(1<<j))/2);
 std::ifstream h(argv[1]);for(auto &p:H)for(int j=0,x;j<16;++j){if(!(h>>x))return 3;p|=b(x);}
 out.open(argv[2]);if(!out)return 2;
 std::map<Set,long long> level{{{},5160960}};
 for(int k=1;k<=std::min(16,target);++k){
    newlevel.clear();
    for(const auto &item:level){
       int words[16];U covered=0;for(int j=0;j<k-1;++j){words[j]=item.first[j];covered|=N[words[j]/2];}
       for(int x=0;x<128;++x)if(!(covered&N[x])){words[k-1]=even(x);store(words,k);}
    }
    level.swap(newlevel);long long mass=0;for(auto &item:level)mass+=5160960/item.second;
    std::cerr<<"packings "<<k<<" classes "<<level.size()<<" labelled "<<mass<<std::endl;
    if(2*(target-k)>8*(target-16)+upper)continue;
    for(const auto &item:level){
       U P=0,covered=0,possibles=0;
       for(int j=0;j<k;++j){int i=item.first[j]/2;P|=b(i);covered|=N[i];}
       // Start from a maximal packing inside the target. Every additional word
       // must meet one of its disjoint balls and therefore loses >=2 sites.
       for(int i=0;i<128;++i)if(!(P&b(i))&&(N[i]&covered))possibles|=b(i);
       extend(P,covered,k,possibles);
    }
 }
 std::cerr<<"counted extensions "<<tested<<" evaluated "<<small<<" survived "<<idx<<"\n";
 for(int t=0;t<=upper;++t)std::cerr<<"holes "<<t<<" count "<<byHoles[t]<<"\n";
}
