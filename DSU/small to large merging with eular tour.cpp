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
vl sz(N,1) , flat(N) , cnt(N,0) , freq(N,0) , col(N) ;
ll timer=0;

unordered_map<ll,vl>qry;
map<pll,ll>ans;

void dfs(vvl &g,ll nod ,ll p){
  for(auto ch:g[nod]){
       if(ch!=p){
        dfs(g,ch,nod);
        sz[nod]+=sz[ch];
     }
  }
}

void solve(vvl &g,ll nod,ll f , ll p){

  ll st=timer , big=-1 , bigs=-1;

  flat[timer++]=nod;

  for(auto ch:g[nod]){
    if(ch!=p && sz[ch]>bigs){
      bigs=sz[ch];
      big=ch;
    }
  }

  for(auto ch:g[nod]){
    if(ch!=p && ch!=big) solve(g,ch,0,nod);
  }

  ll end=timer;

  if(big!=-1) solve(g,big,1,nod);


   for(ll i=st;i<end;i++){
    ll nd=flat[i];
    ll clr=col[nd];
    cnt[clr]++;
    freq[cnt[clr]]++;
  }


  for(auto k:qry[nod]){
    ans[{nod,k}]=freq[k];
  }

  
  if(!f){
    for(ll i=st;i<timer;i++){
      ll nd=flat[i];
      ll clr=col[nd];
      freq[cnt[clr]]--;
      cnt[clr]--;
    }
  }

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
     
     vpl q(m);
     for(auto &[a,b]:q){
      cin>>a>>b;
      qry[a].pb(b);
     }

     dfs(g,1,-1);

     solve(g,1,1,-1);

     for(auto [v,k]:q) cout<<ans[{v,k}]<<endl;
     
    return 0;
}