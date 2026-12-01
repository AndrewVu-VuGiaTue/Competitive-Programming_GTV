#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 1e9 + 7;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Bit Inversions
 * Problem ID: CSES 1188
 * Platform: CSES Problem Set
 * Category: Additional Problems
 * Link: https://cses.fi/problemset/task/1188/
 *
 * Topics:
 *   - Sorted Sets
 *   - Set and Multiset
 *   - Dynamic Interval Maintenance
 *   - Breakpoint Representation
 *   - Local Updates
 *   - Interval Splitting and Merging
 *   - STL Iterators
 *
 * Approach:
 *   Maintain a sorted set of breakpoints, where a breakpoint
 *   i satisfies s[i] != s[i - 1].
 *
 *   Insert sentinel boundaries 0 and N into the set.
 *   The distance between two consecutive breakpoints
 *   represents the length of a maximal equal-bit substring.
 *
 *   Maintain a multiset containing all substring lengths
 *   to retrieve the maximum length efficiently.
 *
 * Key Observation:
 *   Flipping the bit at position x only changes the equality
 *   relationships between:
 *       - s[x - 1] and s[x]
 *       - s[x] and s[x + 1]
 *
 *   Therefore, only breakpoints x and x + 1 need to be toggled.
 *   The original binary string does not need to be updated.
 *
 * Breakpoint Operations:
 *   1. Remove an existing breakpoint x:
 *      Merge two adjacent intervals.
 *      Remove lengths (x - l) and (r - x).
 *      Insert length (r - l).
 *
 *   2. Insert a new breakpoint x:
 *      Split an existing interval into two intervals.
 *      Remove length (r - l).
 *      Insert lengths (x - l) and (r - x).
 *
 *   After each query, the answer is *len.rbegin().
 *
 * Important Implementation Details:
 *   - Initialize both containers only once before all queries.
 *   - Never modify sentinel boundaries 0 and N.
 *   - Use multiset.erase(multiset.find(value)) to remove
 *     exactly one occurrence of a length.
 *   - When inserting a breakpoint, lower_bound(x) directly
 *     points to its right boundary.
 *
 * Time Complexity: O((N + Q) log N)
 * Space Complexity: O(N)
 */

// modify the position x
void modify(ll x, ll n, set<ll> &dif, multiset<ll> &len){
    if(x == 0 || x == n) return; // never change the boundaries
    auto it = dif.lower_bound(x);

    // There are 2 cases:
    // 1st: break point has exsited -> remove
    // 2nd: break point has not existed -> add

    if(*it == x){ // break point has existed -> remove
        auto l = *prev(it);
        auto r = *next(it);
        
        dif.erase(it); // remove break point

        // remove a break point -> merge two substring together -> remove the length of them, add a new one (total of both lengths)
        len.erase(len.find(x - l));  
        len.erase(len.find(r - x)); 
        len.insert(r - l);
    }
    else{ // break point has not existed yet -> add
        auto l = *prev(it);
        auto r = *it; // this already acts as the upper bound r 

        dif.insert(x); // add break point

        // add a break point -> divide a valid substring into 2 parts
        len.erase(len.find(r - l));
        len.insert(x - l);
        len.insert(r - x);
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    ll n = s.size();

    // Define a break point i in which i satisfies s[i] != s[i - 1] -> if we take two continous break point l, r -> length of a valid substring = r - l
    // -> this terminates a longest substring whose each bit is the same
    // -> use a set to maintain break points | a multiset to store the length of different valid substring
    set<ll> dif;
    multiset<ll> len;

     // Insert break points into set
    for(ll i = 1; i < n; i++){
        if(s[i] != s[i - 1]) dif.insert(i);
    }
    dif.insert(0); dif.insert(n); // add these endpoints to process the first and the last substring

    // Initialize for multiset
    for(auto it = next(dif.begin()); it != dif.end(); it++){
        len.insert(*it - *prev(it));
    }

    ll query; cin >> query;
    while(query--){
        ll x; cin >> x; // Problem uses 1-index principle
        x--; // convert into 0-index 
        
        // Observation: when toggling the position x -> only position s[x + 1] and s[x - 1] are affected 
        // if two bits are different from the start -> remove a break point
        // if two bits are the same from the start -> add a break point
        // -> toggle break points x and x + 1 is enough -> meaning: if break point has existed in set -> remove | hasn't -> add
        modify(x, n, dif, len);
        modify(x + 1, n, dif, len);

        cout << *len.rbegin() << " ";
    }
}

