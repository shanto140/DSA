#include <bits/stdc++.h>
using namespace std;
#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define    pb              push_back
using      vl=vector<ll>;
#define    asort(v)        sort(v.begin(),v.end())
#define    dsort(v)        sort(v.rbegin(),v.rend())
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 
#define    rev(v)          reverse (v.begin(),v.end());
#define    upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    sl              set<ll> 
#define    spl             set<pll> 
#define    in          insert
#define    c1            __builtin_popcountll
const ll inf = 1e12;

ll dia(ll start, vector<vpl> &adj, ll n,ll tar) {
    multiset<pll> st;
    vl dis(n + 1, inf),vis(n+1,0);

    
    st.insert({0,start});
    dis[start]=0;
  
    while (!st.empty())
    {
  
      auto [dist,prnt] = *st.begin();
      st.erase(st.begin());

        if(vis[prnt]) continue;

        vis[prnt]=1;

        
        for (auto [wt,child] : adj[prnt]) {

            if (!vis[child] && dis[child] > dist+wt) {
                dis[child] = dist + wt;
                st.insert({dis[child],child});
            } 

        }
    }

    return dis[tar];
}

int main() {
   
   
   ll t;
   cin>>t;
   while(t--){

    ll n,e;
    cin >> n >> e;
    ll a,b;
    cin>>a>>b;
    
    vector<vpl>adj(n+1);
    
    ll u,v,w;

    while(e--){
     cin>>u>>v>>w;
     adj[u].pb({w,v});
     adj[v].pb({w,u});
    }

    

    ll ans=dia(a,adj,n,b);

    if(ans==inf) cout<<"NO"<<endl;
    else cout<<ans<<endl;

   } 

    return 0;
}
