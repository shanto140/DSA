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
#define    c1              __builtin_popcountll

const int MAXA = 5e5 + 9;

int mob[MAXA];
vector<int> divisors[MAXA];
int freqDiv[MAXA];
bool isActive[MAXA];

int arr[MAXA];


void buildmob() {
    mob[1] = 1;
    for (int i = 2; i < MAXA; i++) {
        mob[i]--; 
        for (int j = i + i; j < MAXA; j += i) {
            mob[j] -= mob[i];
        }
    }
}


void update(int x, int cng) {
    for (auto d : divisors[x]) {
        freqDiv[d] += cng;
    }
}

int countCoprime(int x) {
    int res = 0;
    for (auto d : divisors[x]) {
        res += freqDiv[d] * mob[d];
    }
    return res;
}


int main() {
    fast_io;
     
     #ifndef ONLINE_JUDGE
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
    #endif

    buildmob();

    for (int d = 1; d < MAXA; d++) {
        if (mob[d] != 0) {
            for (int multiple = d; multiple < MAXA; multiple += d) {
                divisors[multiple].pb(d);
            }
        }
    }

    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }

    ll ans = 0;

    while (q--) {

        int idx;
        cin >> idx;

        int val = arr[idx];

        if (isActive[idx]) {
            update(val, -1);
            ans -= countCoprime(val);
        } else {
            ans += countCoprime(val);
            update(val,1);
        }

        isActive[idx] ^= 1;

        cout << ans << endl;
        
    }

    return 0;
}

