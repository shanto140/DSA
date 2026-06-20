#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;

using i128 = __int128;
using u128 = unsigned __int128;

using ll  = long long;
using vl  = vector<ll>;
using vvl  = vector<vl>;
using pll = pair<ll,ll>;
using vpl = vector<pll>;
#define fast_io ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define endl '\n'
#define pb              push_back
#define asort(v)        sort(v.begin(),v.end())
#define dsort(v)        sort(v.rbegin(),v.rend())
#define rev(v)          reverse(v.begin(),v.end())
#define upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define c1(x)              __builtin_popcountll(x)
#define debug(x) cerr << #x << " = " << x << endl;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

const ll LOG = 20;
const ll N = 1e5 + 5;
const ll INF = (ll)1e18;

vector<pair<ll,ll>> adj[N];

ll up[N][LOG];
ll depth[N];

ll upMin[N][LOG];
ll upMax[N][LOG];
ll upSum[N][LOG];

void dfs(ll u, ll p, ll w){
    up[u][0] = p;

    upMin[u][0] = w;
    upMax[u][0] = w;
    upSum[u][0] = w;

    for (ll j = 1; j < LOG; j++){
        ll mid = up[u][j - 1];
        up[u][j] = up[mid][j - 1];

        upMin[u][j] = min(upMin[u][j - 1], upMin[mid][j - 1]);
        upMax[u][j] = max(upMax[u][j - 1], upMax[mid][j - 1]);
        upSum[u][j] = upSum[u][j - 1] + upSum[mid][j - 1];
    }

    for (auto [v, wgt] : adj[u]){
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        dfs(v, u, wgt);
    }
}

ll kth_ancestor(ll u, ll k){
    for (ll i = 0; i < LOG; i++)
        if (k & (1LL << i))
            u = up[u][i];
    return u;
}

ll lca(ll u, ll v){
    if (depth[u] < depth[v]) swap(u, v);

    ll diff = depth[u] - depth[v];
    u = kth_ancestor(u, diff);

    if (u == v) return u;

    for (ll i = LOG - 1; i >= 0; i--){
        if (up[u][i] != up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }

    return up[u][0];
}

ll path_sum(ll u, ll v){
    ll L = lca(u, v);

    ll ans = 0;

    ll d1 = depth[u] - depth[L];
    ll d2 = depth[v] - depth[L];

    for (ll i = 0; i < LOG; i++){
        if (d1 & (1LL << i)){
            ans += upSum[u][i];
            u = up[u][i];
        }
    }

    for (ll i = 0; i < LOG; i++){
        if (d2 & (1LL << i)){
            ans += upSum[v][i];
            v = up[v][i];
        }
    }

    return ans;
}

ll path_min(ll u, ll v){
    ll L = lca(u, v);

    ll ans = INF;

    ll d1 = depth[u] - depth[L];
    ll d2 = depth[v] - depth[L];

    for (ll i = 0; i < LOG; i++){
        if (d1 & (1LL << i)){
            ans = min(ans, upMin[u][i]);
            u = up[u][i];
        }
    }

    for (ll i = 0; i < LOG; i++){
        if (d2 & (1LL << i)){
            ans = min(ans, upMin[v][i]);
            v = up[v][i];
        }
    }

    return ans;
}

ll path_max(ll u, ll v){
    ll L = lca(u, v);

    ll ans = -INF;

    ll d1 = depth[u] - depth[L];
    ll d2 = depth[v] - depth[L];

    for (ll i = 0; i < LOG; i++){
        if (d1 & (1LL << i)){
            ans = max(ans, upMax[u][i]);
            u = up[u][i];
        }
    }

    for (ll i = 0; i < LOG; i++){
        if (d2 & (1LL << i)){
            ans = max(ans, upMax[v][i]);
            v = up[v][i];
        }
    }

    return ans;
}

int main()
{
    fast_io;

    ll n, q;
    cin >> n >> q;

    for (ll i = 1; i <= n - 1; i++){
        ll u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    depth[1] = 0;
    dfs(1, 0, 0);

    while (q--){
        ll type;
        cin >> type;

        if (type == 1)
        {
            ll u, v;
            cin >> u >> v;
            cout << path_sum(u, v) << "\n";
        }
        else if (type == 2)
        {
            ll u, v;
            cin >> u >> v;
            cout << path_min(u, v) << "\n";
        }
        else if (type == 3)
        {
            ll u, v;
            cin >> u >> v;
            cout << path_max(u, v) << "\n";
        }
        else
        {
            ll u, v;
            cin >> u >> v;
            cout << lca(u, v) << "\n";
        }
    }

    return 0;
}

// class based



class Tree {
public:
    int n, LOG;
    vector<vector<pll>> adj;

    vl depth;
    vvl mn, mx, sum ,up;

    Tree(int n) {
        this->n = n;
        LOG = 20;

        adj.assign(n + 1, {});

        up.assign(n + 1,vl(LOG, 0));
        depth.assign(n + 1, 0);

        mn.assign(n + 1, vl(LOG, LLONG_MAX));
        mx.assign(n + 1, vl(LOG, LLONG_MIN));
        sum.assign(n + 1, vl(LOG, 0));
    }

    void add_edge(int u, int v, ll w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void dfs(int u, int p, ll w) {
        up[u][0] = p;

        mn[u][0] = w;
        mx[u][0] = w;
        sum[u][0] = w;

        for (int j = 1; j < LOG; j++) {
            int mid = up[u][j - 1];

            up[u][j] = up[mid][j - 1];

            mn[u][j] = min(mn[u][j - 1], mn[mid][j - 1]);
            mx[u][j] = max(mx[u][j - 1], mx[mid][j - 1]);
            sum[u][j] = sum[u][j - 1] + sum[mid][j - 1];
        }

        for (auto [v, wgt] : adj[u]) {
            if (v == p) continue;

            depth[v] = depth[u] + 1;
            dfs(v, u, wgt);
        }
    }

    int kth_ancestor(int u, int k) {
        for (int i = 0; i < LOG; i++) {
            if (k & (1 << i)) {
                u = up[u][i];
            }
        }
        return u;
    }

    int lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);

        u = kth_ancestor(u, depth[u] - depth[v]);

        if (u == v) return u;

        for (int i = LOG - 1; i >= 0; i--) {
            if (up[u][i] != up[v][i]) {
                u = up[u][i];
                v = up[v][i];
            }
        }

        return up[u][0];
    }

    ll path_sum(int u, int v) {
        int L = lca(u, v);
        ll ans = 0;

        int d1 = depth[u] - depth[L];
        int d2 = depth[v] - depth[L];

        for (int i = 0; i < LOG; i++) {
            if (d1 & (1 << i)) {
                ans += sum[u][i];
                u = up[u][i];
            }
        }

        for (int i = 0; i < LOG; i++) {
            if (d2 & (1 << i)) {
                ans += sum[v][i];
                v = up[v][i];
            }
        }

        return ans;
    }

    ll path_min(int u, int v) {
        int L = lca(u, v);
        ll ans = LLONG_MAX;

        int d1 = depth[u] - depth[L];
        int d2 = depth[v] - depth[L];

        for (int i = 0; i < LOG; i++) {
            if (d1 & (1 << i)) {
                ans = min(ans, mn[u][i]);
                u = up[u][i];
            }
        }

        for (int i = 0; i < LOG; i++) {
            if (d2 & (1 << i)) {
                ans = min(ans, mn[v][i]);
                v = up[v][i];
            }
        }

        return ans;
    }

    ll path_max(int u, int v) {
        int L = lca(u, v);
        ll ans = LLONG_MIN;

        int d1 = depth[u] - depth[L];
        int d2 = depth[v] - depth[L];

        for (int i = 0; i < LOG; i++) {
            if (d1 & (1 << i)) {
                ans = max(ans, mx[u][i]);
                u = up[u][i];
            }
        }

        for (int i = 0; i < LOG; i++) {
            if (d2 & (1 << i)) {
                ans = max(ans, mx[v][i]);
                v = up[v][i];
            }
        }

        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    Tree tree(n);

    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        tree.add_edge(u, v, w);
    }

    tree.depth[1] = 0;
    tree.dfs(1, 0, 0);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u, v;
            cin >> u >> v;
            cout << tree.path_sum(u, v) << "\n";
        }
        else if (type == 2) {
            int u, v;
            cin >> u >> v;
            cout << tree.path_min(u, v) << "\n";
        }
        else if (type == 3) {
            int u, v;
            cin >> u >> v;
            cout << tree.path_max(u, v) << "\n";
        }
        else {
            int u, v;
            cin >> u >> v;
            cout << tree.lca(u, v) << "\n";
        }
    }
    
    return 0;
}