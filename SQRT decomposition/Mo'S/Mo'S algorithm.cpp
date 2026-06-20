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

/*
 here using sqrt decomposition idea where dividing array into sqrt(size) no of block and handling reordering of queries .
 Only applicable for offline query 
*/

const ll N=1e5+1;

ll block_size;
ll distinct_cnt = 0;

vl freq;

struct Query {
    ll l, r, idx;
};

bool cmp(const Query &a, const Query &b) {
    ll blockA = a.l / block_size;   // by dividing index with block_size we get block number.
    ll blockB = b.l / block_size;   
    if (blockA != blockB) return a.l < b.l;
    return a.r < b.r;
}

void add(ll x) {
    if (freq[x] == 0) distinct_cnt++;
    freq[x]++;
}

void remove(ll x) {
    freq[x]--;
    if (freq[x] == 0) distinct_cnt--;
}

int main() {
    fast_io;

    ll t;
    cin >> t;

    for (ll tc = 1; tc <= t; tc++){
        ll n, q;
        cin >> n >> q;
        
        vl v(n);
        for(auto &d:v) cin>>d;
        
        vector<Query> queries(q);

        for (ll i = 0; i < q; i++) {
            cin >> queries[i].l >> queries[i].r;
            queries[i].l--;  
            queries[i].r--;
            queries[i].idx = i;
        }

        block_size = sqrt(n);
        sort(queries.begin(), queries.end(), cmp);

        freq.assign(N,0);
        distinct_cnt = 0;

        vl ans(q);
        ll curL = 0, curR = -1;

        for (auto &q : queries) {
            while (curL > q.l) add(v[--curL]);
            while (curR < q.r) add(v[++curR]);
            while (curL < q.l) remove(v[curL++]);
            while (curR > q.r) remove(v[curR--]);

            ans[q.idx] = distinct_cnt;
        }

        cout << "Case " << tc << ":" << endl;
        for (ll i = 0; i < q; i++) cout << ans[i] << endl;
    }

    return 0;
}