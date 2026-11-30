// Independent enumeration from the 16..21 parity-cover catalogue. For level
// 22 all labelled one-word extensions of every representative are used directly.
// Local costs come from hitting sets of the original edge symmetric differences.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using Bits=__uint128_t;
Bits unit(int i){return Bits(1)<<i;}
int first(Bits x){return uint64_t(x)?__builtin_ctzll(uint64_t(x)):64+__builtin_ctzll(uint64_t(x>>64));}
int cnt(Bits x){return __builtin_popcountll(uint64_t(x))+__builtin_popcountll(uint64_t(x>>64));}
Bits neighbors[128],part[240];int lowTotal,highTotal,mode;
unsigned long long parents=0,facets=0,considered=0,passed=0;
std::map<std::array<int,4>,long long> spectrum;
bool fill(Bits holes,int budget){
 if(budget<0)return false;
 if(cnt(holes)<=budget)return true;
 if(!budget)return false;
 Bits y=neighbors[first(holes)];
 while(y){int z=first(y);y&=y-1;if(fill(holes&~neighbors[z],budget-1))return true;}
 return false;
}
struct Parent{
 Bits fixed,privateSites[128]{},eligibleRemovals=0,redF=0;
 unsigned local[128]{};int v[22]{},size=0;
 Parent(Bits F):fixed(F){
    ++parents;
    for(Bits f=F;f;f&=f-1)v[size++]=first(f);
    for(int y=0;y<128;++y){
        for(int j=0;j<size;++j)if(neighbors[y]&unit(v[j]))local[y]|=1u<<j;
        if(!local[y])std::abort();
        if(!(local[y]&(local[y]-1)))privateSites[__builtin_ctz(local[y])]|=unit(y);
    }
    for(int j=0;j<size;++j){
        if(!privateSites[j])redF|=unit(v[j]);else eligibleRemovals|=unit(j);
    }
 }
 bool locallyPossible(Bits P,Bits S,Bits T,int budget){
    Bits ban=0;
    for(Bits s=S;s;s&=s-1)ban|=neighbors[first(s)];
    if(ban&T)return false;
    // Clauses with no fixed-half witness are open balls with at most one
    // point removed. Intersect all unsatisfied clauses to test cost one.
    Bits extra1=0,extra2=0;
    for(int x=0;x<128;++x){
        Bits opts=neighbors[x]&~(ban|T), common=opts;
        bool unsatisfied=(!(S&unit(x)) && !(neighbors[x]&T));
        for(Bits n=neighbors[x];n;n&=n-1){
            int y=first(n);
            if(neighbors[y]&P&~unit(x))continue;
            Bits clause=neighbors[x]&~unit(y);
            if(clause&T)continue;
            if(!(clause&opts))return false;
            common&=clause;unsatisfied=true;
        }
        if(!unsatisfied)continue;
        if(!opts)return false;
        extra1|=unit(x);
        if(!common){if(cnt(opts)<2)return false;extra2|=unit(x);}
    }
    for(Bits h:part)if(cnt(h&extra1)+cnt(h&extra2)+cnt(T)>budget)return false;
    return true;
 }
 void visit(unsigned removed,Bits P,Bits knownHoles,Bits choices){
    int k=cnt(P),t=cnt(knownHoles);if(8*k<128-highTotal||t>highTotal)return;
    ++facets;
    if(mode==21||!fill(knownHoles,21-k)){
        Bits red=redF;
        // Removing words may give an originally redundant center a new private point.
        for(int y=0;y<128;++y){
            unsigned cover=local[y]&~removed;
            if(cover&&!(cover&(cover-1)))red&=~unit(v[__builtin_ctz(cover)]);
        }
        for(Bits S=red;;S=(S-1)&red){
            int s=cnt(S);
            if(s+t>=lowTotal&&s+t<=highTotal && (mode==21||!fill(S,21-(40-k)))){
                ++considered;
                if(locallyPossible(P,S,knownHoles,40-k)){
                    ++spectrum[{k,s,t,fill(S,mode-(40-k))}];++passed;
                }
            }
            if(!S)break;
        }
    }
    if(t==highTotal||8*(k-1)<128-highTotal)return;
    while(choices){
        int j=first(choices);choices&=choices-1;
        if(t+cnt(privateSites[j])>highTotal)continue;
        unsigned next=removed|(1u<<j);
        Bits holes=knownHoles,nb=neighbors[v[j]];
        while(nb){int y=first(nb);nb&=nb-1;if(!(local[y]&~next))holes|=unit(y);}
        visit(next,P&~unit(v[j]),holes,choices);
    }
 }
 void process(){visit(0,fixed,0,eligibleRemovals);}
};
int main(int argc,char**argv){
 if(argc!=6)return 2;mode=std::atoi(argv[3]);lowTotal=std::atoi(argv[4]);highTotal=std::atoi(argv[5]);
 std::ifstream a(argv[1]),b(argv[2]);if(!a||!b)return 2;
 for(int i=0;i<128;++i){int x=2*i+__builtin_parity((unsigned)i);for(int j=0;j<8;++j)neighbors[i]|=unit((x^(1<<j))/2);}
 for(auto &p:part)for(int j=0,y;j<16;++j){if(!(b>>y))return 3;p|=unit(y);}
 std::string line;while(std::getline(a,line)){
    std::istringstream in(line);int k,flag,x;in>>k>>flag;Bits P=0;
    for(int j=0;j<k;++j){if(!(in>>x))return 4;P|=unit(x/2);}
    if(mode==21)Parent(P).process();
    else if(k==21){for(int i=0;i<128;++i)if(!(P&unit(i)))Parent(P|unit(i)).process();}
 }
 for(auto &it:spectrum){for(int x:it.first)std::cout<<x<<" ";std::cout<<it.second<<"\n";}
 std::cout<<"parents "<<parents<<" faces "<<facets<<" tested "<<considered<<" survivors "<<passed<<"\n";
}
