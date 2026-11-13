#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
/*
 * Problem: Family Tree
 * Contest: USACO 2018 US Open - Bronze, Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=833
 *
 * Topics:
 *   - Graph Theory / Rooted Trees
 *   - Tree Traversal
 *   - Ancestor Tracing
 *   - Lowest Common Ancestor (LCA) Concept
 *   - Maps / Case Analysis
 *
 * Key Observation:
 *   Each cow has at most one mother, so the family
 *   relationships form a rooted forest.
 *
 *   By storing parent[child] = mother, we can trace
 *   the ancestors of any cow without constructing
 *   a full adjacency list.
 *
 * Approach:
 *   1. Store all mother-child relationships in a map.
 *
 *   2. Check whether the two cows are siblings
 *      (they share the same mother).
 *
 *   3. Trace the ancestors of the first cow:
 *      - If the second cow is an ancestor,
 *        determine the mother/grand-mother relation.
 *      - If the second cow is a sibling of an
 *        ancestor, determine the aunt relation.
 *
 *   4. Swap the two cows and repeat step 3 to
 *      check the reverse relationship.
 *
 *   5. If no direct relationship is found,
 *      trace both cows to their oldest ancestors.
 *
 *      - Same root: COUSINS
 *      - Different roots: NOT RELATED
 *
 *   6. Use the number of generations (depth)
 *      to determine the appropriate "great-"
 *      and "grand-" prefixes.
 *
 * Complexity:
 *   N = Number of mother-child relationships
 *
 *   Time:  O(N log N)
 *   Space: O(N)
 *
 * Notes:
 *   - Use map.count() before map.at() to avoid
 *     accessing nonexistent parent relationships.
 *   - Every execution path of the trace lambda
 *     must return a boolean value.
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("family.in", "r", stdin);
    freopen("family.out", "w", stdout);
    ll n; cin >> n;
    string c1, c2; cin >> c1 >> c2;
    map<string, string> parent; // store parent of node u
    for(ll i = 0; i < n; i++){
        string u, v; cin >> u >> v;
        parent[v] = u;
    }
    // Handling case by case: c2 is *mother of c1 if c2 is ancestor of c1
    // c2 is *aunt of c1 if c2 share siblings with some ancestor of c1
    // c2 and c1 counsin of they share the same ancestor
    // c2 and c1 is sibilings if they share the same mother (parent)
    if(parent.count(c1) && parent.count(c2) && parent.at(c1) == parent.at(c2)){ // count to check key existence
        cout << "SIBLINGS"; // avoid using parent[] because this makes the map create a key that should not exist for this problem
        return 0;
    }
    // trace back to lowest ancestor ~ this function handles two most important cases first: mother and aunt
    auto trace = [&](string c1, string c2){
        string cur = c1;
        ll depth = 0; // used to print great
        while(true){
            if(cur == c2){ // mother case
                cout << cur << " is" << " the ";
                for(ll i = 0; i < depth - 2; i++)cout << "great-";
                if(depth > 1)cout << "grand-";
                cout << "mother of " << c1;
                return true; // exit execution
            }
            if(parent.count(cur) && parent.count(c2) && parent.at(cur) == parent.at(c2)){ // aunt case
                cout << c2 << " is" << " the ";
                for(ll i = 0; i < depth - 1; i++)cout << "great-";
                cout << "aunt of " << c1;
                return true;
            }
            if(parent.count(cur) == 0)break; //no longer exist an ancestor for tracing
            cur = parent.at(cur); // update parent
            depth++; 
        }
        return false;
    };
    if(trace(c1, c2))return 0;
    swap(c1, c2); // in case c1 is predecessor of c2
    if(trace(c1, c2))return 0;
    // There are two cases left: Cousins and Unrelated
    auto trace_cousins = [&](string c){
        while(parent.count(c)) c = parent.at(c);
        return c;
    };
    if(trace_cousins(c1) == trace_cousins(c2)){
        cout << "COUSINS"; // same ancestor
    }
    else cout << "NOT RELATED"; 
}
