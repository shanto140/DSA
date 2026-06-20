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
const int ALPHA = 26;

int nxt[MAXN][ALPHA];
bool isEnd[MAXN];
int ptr = 1; 


void insert(string s) {
    int node = 0;

    for (char c : s) {
        int id = c - 'a';
         
        if (!nxt[node][id]) {
            nxt[node][id] = ptr++;
        }

        node = nxt[node][id];
    }

    isEnd[node] = true;
}


bool search_word(string s) {
    int node = 0;

    for (char c : s) {
        int id = c - 'a';

        if (!nxt[node][id]) return false;
        
        node = nxt[node][id];
    }

    return isEnd[node];
}


bool search_prefix(string s) {
    int node = 0;

    for (char c : s) {
        int id = c - 'a';

        if (!nxt[node][id]) return false;

        node = nxt[node][id];
    }

    return true;
}


void reset_trie() {
    for (int i = 0; i < ptr; i++) {
        isEnd[i] = false;
        for (int j = 0; j < 26; j++) {
            nxt[i][j] = 0;
        }
    }
    ptr = 1;
}



int main() {
    fast_io;

    string a = "cat";
    string b = "car";
    string c = "shanto";

    insert(a);
    insert(b);
    insert(c);

    cout << search_word("cat") << endl;
    cout << search_word("car") << endl;
    cout << search_prefix("ca") << endl;
    cout << search_prefix("ca") << endl;

    return 0;
}