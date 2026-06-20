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

vl parent(N);
vl siz(N);

void make(ll v){
    parent[v]=v;
    siz[v]=1;
}

ll find(ll v){
    if(parent[v]==v) return v;
    
    // path compression
    return parent[v]=find(parent[v]);
}

// merging group of a and b in basis size ,or basis
void Union(ll a,ll b){
   a=find(a);
   b=find(b);

   // Union by size
   if(siz[b]<siz[a]){
    parent[b]=a;
    siz[a]+=siz[b];
   }
   else{
    parent[a]=b;
    siz[b]+=siz[a];
   }
}

int main() {
    fast_io;
    
    ll n,m;
    cin>>n>>m;

    for(ll i=1;i<=n;i++) make(i);


   // code of counting component after adding (u,v) edge using DSU

    ll u,v;
    ll mx=1 , com=n;
    while(m--){

     cin>>u>>v;
     if(find(u)!=find(v)){
       com--;
       Union(u,v);
     }

     ll x=find(u);

     mx=max(mx,siz[x]);


     cout<<com<<" "<<mx<<endl;

    }
    return 0;
}
