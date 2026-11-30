// For each of the 1,024 edges, record if this half fails to hit the actual
// closed-neighborhood symmetric difference. Two halves identify all edges
// exactly when the two failure masks do not meet.
#include <algorithm>
#include <array>
#include <bitset>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <set>
#include <string>
using Half=std::bitset<256>;using Edges=std::bitset<1024>;
Edges absent(const Half &p){
 Edges e;
 for(int box=0;box<128;++box){
    int x=2*box+__builtin_parity((unsigned)box);
    for(int d=0;d<8;++d){
        int y=x^(1<<d);bool hit=false;
        for(int j=0;j<8 && !hit;++j)if(j!=d)hit=p[x^(1<<j)]||p[y^(1<<j)];
        if(!hit)e.set(box*8+d);
    }
 }
 return e;
}
int remap(int x,const std::array<int,8>&p){
 int a=0;for(int j=0;j<8;++j)if(x&(1<<j))a^=1<<p[j];return a;
}
std::vector<int> normalize(std::vector<int> word,int u,int v){
 std::array<int,8> p{};int changed=0,other=2;
 for(int k=0;k<8;++k)if((u^v)&(1<<k))p[k]=changed++;else p[k]=other++;
 for(int &x:word)x=remap(x^u,p);
 std::sort(word.begin(),word.end());return word;
}
int main(int argc,char**argv){
 if(argc!=2)return 2;std::ifstream f(argv[1]);if(!f)return 3;
 std::set<std::vector<int>> ev,od;std::string line;
 while(std::getline(f,line)){
    std::istringstream row(line);int id,k,s,t,u,v;row>>id>>k>>s>>t;std::vector<int> a(k);
    for(int &q:a)row>>q;row>>u>>v;
    if(k==19 && (s!=0 || t!=2 || __builtin_popcount((unsigned)(u^v))!=2))return 4;
    if((k==19||k==21)&&__builtin_popcount((unsigned)(u^v))==2)
       (k==19?od:ev).insert(normalize(a,u,v));
 }
 std::vector<Edges> even;for(auto &a:ev){Half h;for(int q:a)h.set(q);even.push_back(absent(h));}
 std::array<int,8> perm={0,1,2,3,4,5,6,7};long long checks=0,hits=0;
 do{
    if(remap(3,perm)!=3)continue;
    for(int shift:{0,3})for(auto &a:od){
        Half h;for(int x:a)h.set(remap(x,perm)^shift);
        Edges missing=absent(h);
        for(auto &e:even){++checks;if((missing&e).none())++hits;}
    }
 }while(std::next_permutation(perm.begin(),perm.end()));
 std::cout<<"rooted even "<<even.size()<<" odd "<<od.size()<<" relative tests "<<checks<<" hits "<<hits<<"\n";
 return hits!=0;
}
