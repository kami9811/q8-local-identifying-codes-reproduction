// Portable adapter for the bundled independent cube isometry implementation.
extern "C" long long slowcanon(int n,int k,const int*words,int*result,long long*tested);
extern "C" int canonical(int n,int k,const int*words,int*result,long long*order){
    long long tested=0;*order=slowcanon(n,k,words,result,&tested);
    return *order<=0;
}
