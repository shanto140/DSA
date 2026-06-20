
/*

  375D - Tree and Queries

  Here Firstly decompose tree according to visiting order by dfs  using Euler tour. then applying Mo's to this dicomposed node vector

  This problem also can be solved using DSU small to large merging with Euler Tour

*/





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
#define    rev(v)          reverse(v.begin(),v.end()) 
#define    upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    sl              set<ll> 
#define    spl             set<pll> 
#define    in              insert
#define    c1              __builtin_popcountll

const ll N=1e5+2 ;
vl sz(N,1) , flat(N) , cnt(N,0) , freq(N,0) , col(N) , start(N) , last(N);
ll timer=0 ,block;
           
struct Node{
    ll l , r , idx , k;
};

bool cmp(Node &a,Node &b) {
    ll blockA = a.l / block;
    ll blockB = b.l / block;
    if(blockA != blockB) return blockA < blockB;
    return a.r < b.r;
}
                                   
void EulerTour(vvl &g,ll nod,ll p){

   start[nod]=timer;
   flat[timer++]=nod;
   for(auto ch:g[nod]){
    if(ch!=p) EulerTour(g,ch,nod);
   }
   last[nod]=timer-1;

}

void add(ll idx){
  ll c=col[flat[idx]];
  cnt[c]++;
  freq[cnt[c]]++;
}

void remove(ll idx){
  ll c=col[flat[idx]];
  freq[cnt[c]]--;
  cnt[c]--;
}

int main(){
 
     ll n,m;
     cin>>n>>m;
     for(ll i=1;i<=n;i++) cin>>col[i];
     vvl g(n+1);
     for(ll i=1;i<n;i++){
      ll u,v;
      cin>>u>>v;
      g[u].pb(v);
      g[v].pb(u);
     }

     timer=0;
     block=sqrt(n);
     EulerTour(g,1,-1);
     
     Node queries[m];
     for(ll i=0;i<m;i++){
        ll k,v;
        cin>>v>>k;
        queries[i].l=start[v];
        queries[i].r=last[v];
        queries[i].idx=i;
        queries[i].k=k;
     }

     sort(queries, queries+m,cmp);
     
     ll curL=0 ,curR=-1;
     vl ans(m);
     for(auto q: queries){
        while(curR < q.r) add(++curR);
        while(curL > q.l) add(--curL);
        while(curR > q.r) remove(curR--);
        while(curL < q.l) remove(curL++);
        ans[q.idx] = freq[q.k];
     }

     for(auto d:ans) cout<<d<<endl;
 
     
    return 0;
}