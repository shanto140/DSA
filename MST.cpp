#include <bits/stdc++.h>
using namespace std;

#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define    pb              push_back
using      vl=vector<ll>;
#define    vvl             vector<vl>
#define    sl              set<ll> 
#define    spl             set<pair<ll,ll>> 
#define    in              insert
#define    c1              __builtin_popcountll

// ---------------- DSU ----------------
const ll N = 2e5+5;
vl parent(N), sz(N,1);

ll find_parent(ll u){
    if(parent[u]==u) return u;
    return parent[u] = find_parent(parent[u]); // path compression
}

void union_sets(ll u,ll v){
    u = find_parent(u);
    v = find_parent(v);
    if(u==v) return;
    if(sz[u]<sz[v]) swap(u,v); // union by size
    parent[v] = u;
    sz[u] += sz[v];
}

// ---------------- Kruskal MST ----------------
ll kruskal(ll n, vector<pair<ll,pair<ll,ll>>> &edges){
    for(ll i=1;i<=n;i++) parent[i]=i, sz[i]=1;

    // sort by weight (first of pair)
    sort(edges.begin(), edges.end());

    ll mst_weight = 0;
    for(auto &e: edges){
        ll w = e.first;
        ll u = e.second.first;
        ll v = e.second.second;

        if(find_parent(u) != find_parent(v)){
            union_sets(u, v);
            mst_weight += w;
            // optional: store MST edges
            // cout << u << " " << v << " " << w << endl;
        }
    }

    return mst_weight;
}

// ---------------- Driver ----------------
int main(){
    fast_io;

    ll n,m;
    cin >> n >> m; // nodes, edges

    vector<pair<ll,pair<ll,ll>>> edges(m);
    for(ll i=0;i<m;i++){
        ll u,v,w;
        cin >> u >> v >> w;
        edges[i] = {w,{u,v}};
    }

    ll ans = kruskal(n, edges);
    cout << ans << endl;

    return 0;
}
