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

const int MAXN = 2e6;
const int B = 31; 

int nxt[MAXN][2];
int cnt[MAXN];
int ptr = 1;

void insert(int num) {
    int node = 0;

    for (int i = B; i >= 0; i--) {
        int bit = (num >> i) & 1;

        if (!nxt[node][bit]) {
            nxt[node][bit] = ptr++;
        }

        node = nxt[node][bit];
        cnt[node]++;
    }
}

int maxXor(int num) {
    int node = 0;
    int ans = 0;

    for (int i = B; i >= 0; i--) {
        int bit = (num >> i) & 1;

        int want = bit ^ 1; 

        if (nxt[node][want]) {
            ans |= (1 << i);
            node = nxt[node][want];
        } else {
            node = nxt[node][bit];
        }
    }

    return ans;
}

int minXor(int num) {
    int node = 0;
    int ans = 0;

    for (int i = B; i >= 0; i--) {
        int bit = (num >> i) & 1;

        int want = bit; 

        if (nxt[node][want]) {
            node = nxt[node][want];
        } else {
            ans |= (1 << i);
            node = nxt[node][want ^ 1];
        }
    }

    return ans;
}

// subarray er khetre 0 must insert kora lagbe sobar aga