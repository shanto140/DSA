 
#include <bits/stdc++.h>
using namespace std;

#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL)
#define    pb              push_back
using      vl=vector<ll>;
#define    vvl             vector<vl>
#define    asort(v)        sort(v.begin(),v.end())
#define    dsort(v)        sort(v.rbegin(),v.rend())
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 
#define    rev(v)          reverse (v.begin(),v.end())
#define    upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    sl              set<ll> 
#define    spl             set<pll> 
#define    in              insert
#define    c1              __builtin_popcountll

int timer;
vl disc, low;
vector<bool> visited;
vvl adj;
set<ll> articulation_points;

void AP_DFS(ll u, ll parent){

    visited[u] = true;
    disc[u] = low[u] = ++timer;

    ll children = 0;

    for(ll v : adj[u]){
        if(v == parent) continue;

        if(!visited[v]){
            
            children++;
            AP_DFS(v, u);

            low[u] = min(low[u], low[v]);

            if(parent != -1 && low[v] >= disc[u]) articulation_points.insert(u);
            
        }else {
            low[u] = min(low[u], disc[v]);
        }
    }

    if(parent == -1 && children >= 2)  articulation_points.insert(u);
}

int main(){
    fast_io;

    ll n, m;
    cin >> n >> m;

    adj.assign(n+1, vl());
    disc.assign(n+1, 0);
    low.assign(n+1, 0);
    visited.assign(n+1, false);
    articulation_points.clear();
    timer = 0;

    for(ll i=0;i<m;i++){
        ll u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u); 
    }

    for(ll i=1;i<=n;i++){
        if(!visited[i]) AP_DFS(i, -1);
    }

    cout << "Articulation Points: ";
    for(ll ap : articulation_points) cout << ap << " ";
    cout << endl;

    return 0;
}
