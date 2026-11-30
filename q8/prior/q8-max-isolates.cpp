// Enumerate neighborhoods of the sixteen isolated codewords and all eight P3 components.
#include <cstdio>
#include <cstdint>
#include <vector>
#include <array>
#include <set>
#include <bitset>
#include <algorithm>
#include <cassert>
using namespace std;
using Mask=bitset<256>;
Mask s; int degs[256]{}; set<string> shapes;
vector<int> ns(int x){vector<int> v; for(int j=0;j<8;j++)v.push_back(x^(1<<j)); return v;}
void add(int x,int d){s.set(x,d>0);for(int y:ns(x))degs[y]+=d;}
bool safe(int x){if(s[x])return false;for(int y:ns(x))if(degs[y]>=2)return false;return true;}
void isolate_shapes(int count){
    int best=10;vector<int> cand;
    for(int y=0;y<256;y++)if(degs[y]==1){
        if(count==16)return;vector<int> possible;for(int x:ns(y))if(safe(x))possible.push_back(x);
        if(possible.empty())return;if((int)possible.size()<best){best=possible.size();cand=possible;}}
    if(best==10){if(count==16)shapes.insert(s.to_string());return;}
    for(int x:cand){add(x,1);isolate_shapes(count+1);add(x,-1);}
}
struct Option{int anchor,x,y;Mask even;};
vector<Option> options;vector<int> covering[256];Mask target;vector<int> choice;
unsigned long long totals=0;
void cover(Mask covered){
    if(covered==target){
        assert(choice.size()==8);totals++;printf("tiling");
        for(auto ix:choice){auto op=options[ix];printf(" %d:%d,%d",op.anchor,op.x,op.y);}puts("");return;}
    int best=1000;vector<int> cand;
    for(int x=0;x<256;x++)if(target[x]&&!covered[x]){
        vector<int> possible;for(int i:covering[x])if((covered&options[i].even).none())possible.push_back(i);
        if(possible.empty())return;if((int)possible.size()<best){cand=possible;best=cand.size();}}
    for(auto ix:cand){choice.push_back(ix);cover(covered|options[ix].even);choice.pop_back();}
}
void leaf_tilings(const Mask& S){
    Mask nS;for(int x=0;x<256;x++)if(S[x])for(int y:ns(x))nS.set(y);
    vector<int> centers;
    target.reset();for(int x=0;x<256;x++)if(!__builtin_parity((unsigned)x)&&!S[x]){
        target.set(x);bool ok=true;for(int y:ns(x))if(nS[y])ok=false;if(ok)centers.push_back(x);}
    assert(centers.size()==16);
    for(unsigned v=0;v<(1u<<16);v++)if(__builtin_popcount(v)==8){
        vector<int> anchors;Mask nA;bool valid=true;
        for(int i=0;i<16;i++)if(v>>i&1){int x=centers[i];anchors.push_back(x);
            for(int y:ns(x)){if(nA[y])valid=false;nA.set(y);}}
        if(!valid)continue;assert((nA|nS).count()==128);
        options.clear();for(auto &t:covering)t.clear();
        for(int x:anchors){auto adj=ns(x);for(int j=0;j<8;j++)for(int k=0;k<j;k++){
            int a=adj[j],b=adj[k];Mask q;for(int z:ns(a))q.set(z);for(int z:ns(b))q.set(z);
            assert(q.count()==14 && (q&~target).none());int ix=options.size(); options.push_back({x,a,b,q});
            for(int z=0;z<256;z++)if(q[z])covering[z].push_back(ix);}}
        cover(Mask());
    }
}
int main(){
    add(0,1);for(int q:{3,12,48,192})add(q,1);isolate_shapes(5);
    printf("normalized_shapes %zu\n",shapes.size());
    for(auto &pat:shapes){Mask S(pat);printf("shape");for(int i=0;i<256;i++)if(S[i])printf(" %d",i);puts("");leaf_tilings(S);}
    printf("tilings %llu\n",totals);
}
