#include <bits/stdc++.h>
using namespace std;

#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define    pb              push_back
using      vl=vector<ll>;
#define    vvl             vector<vl>
#define    asort(v)        sort(v.begin(),v.end())
#define    dsort(v)        sort(v.rbegin(),v.rend())
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 
#define    rev(v)          reverse(v.begin(),v.end());
#define    upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    sl              set<ll> 
#define    spl             set<pll> 
#define    in              insert
#define    c1              __builtin_popcountll

const ll N=1e6+1;
const ll mod=998244353;

vpl p(N) ;
vl siz(N);

void make(ll v){
    p[v]={v,0};
    siz[v]=1;
}

pll find(ll v){

    if(p[v].first==v) return {v,p[v].second};

    pll pr=find(p[v].first);
    p[v].first = pr.first;
    p[v].second+=pr.second;

    return p[v];
}

void Union(ll a,ll b , ll w){
   pll pa=find(a);
   pll pb=find(b);

    if(siz[pa.first]>siz[pb.first]){
      
        w=pa.second-pb.second-w;
        p[pb.first]={pa.first , w};
        siz[pa.first]+=siz[pb.first];
    }
    else{
        w=w-(pa.second-pb.second);
        p[pa.first]={pb.first,w};
        siz[pb.first]+=siz[pa.first];
    }
}

int main() {
    fast_io;
     

    

    return 0;
}
