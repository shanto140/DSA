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

int n, m;
vvl adj;

vl disc, low;
int timer = 0;

stack<pair<ll,ll>> st;
vector<vector<ll>> bcc;
vector<bool> isArt;
vl vis_comp;
vvl tree;


void dfs(ll u, ll parent){

    disc[u] = low[u] = ++timer;
    ll children = 0;

    for(ll v : adj[u]){

        if(v == parent) continue;

        if(!disc[v]){
            
            children++;

            st.push({u, v});
            dfs(v, u);

            low[u] = min(low[u], low[v]);

            if(low[v] >= disc[u]){

                if(parent != -1 || children > 1) isArt[u] = true; 

                vector<ll> comp;
                unordered_map<ll,int> seen;

                while(true){
                    auto e = st.top(); st.pop();

                    ll a = e.first, b = e.second;

                    if(!seen[a]) {
                        comp.pb(a);
                        seen[a] = 1;
                    }
                    if(!seen[b]) {
                        comp.pb(b);
                        seen[b] = 1;
                    }

                    if(a == u && b == v) break;
                }

                bcc.pb(comp);
            }
        }
        else if (disc[v] < disc[u]){
          st.push({u, v});
          low[u] = min(low[u], disc[v]);
        }
    }
}

int main(){

    fast_io;

    cin >> n >> m;

    adj.assign(n+1, vl());
    disc.assign(n+1, 0);
    low.assign(n+1, 0);
    isArt.assign(n+1, false);

    for(int i = 0; i < m; i++){
        ll u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    for(int i = 1; i <= n; i++){
        if(!disc[i]){
            dfs(i, -1);

            if(!st.empty()){
                vector<ll> comp;
                unordered_map<ll,int> seen;

                while(!st.empty()){
                    auto e = st.top(); st.pop();

                    if(!seen[e.first]) comp.pb(e.first), seen[e.first] = 1;
                    if(!seen[e.second]) comp.pb(e.second), seen[e.second] = 1;
                }

                bcc.pb(comp);
            }
        }
    }


    int bcnt = bcc.size();
    tree.assign(n + bcnt + 1, vl());

    for(int i = 0; i < bcnt; i++){

        int block_id = n + i + 1;

        for(auto u : bcc[i]){

            if(isArt[u]){
                tree[u].pb(block_id);
                tree[block_id].pb(u);
            }
        }
    }
    
    cout << "Articulation Points:\n";
    for(int i = 1; i <= n; i++){
        if(isArt[i]) cout << i << " ";
    }
    cout << endl;

    cout << "BCCs:\n";
    for(auto &c : bcc){
        for(auto x : c) cout << x << " ";
        cout << endl;
    }

    return 0;
}