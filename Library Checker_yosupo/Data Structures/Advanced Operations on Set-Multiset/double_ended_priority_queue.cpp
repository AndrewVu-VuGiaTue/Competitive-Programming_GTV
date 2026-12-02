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
 * Problem: Double-Ended Priority Queue
 * Platform: Library Checker (Yosupo Judge)
 * Link: https://judge.yosupo.jp/problem/double_ended_priority_queue
 *
 * Topics:
 *   - Sorted Sets
 *   - Multiset
 *   - Double-Ended Priority Queue (DEPQ)
 *   - Dynamic Minimum/Maximum Extraction
 *   - STL Iterators
 *   - Balanced Binary Search Tree
 *
 * Approach:
 *   Maintain a multiset containing all currently available
 *   elements in sorted order.
 *
 *   Unlike a conventional priority queue, a multiset allows
 *   efficient access to both the minimum and maximum elements
 *   while supporting duplicate values and dynamic updates.
 *
 * Query Operations:
 *   1. Type 0 (Insert):
 *      Insert a new element x into the multiset.
 *
 *   2. Type 1 (Extract Minimum):
 *      Access the smallest element using s.begin().
 *      Output its value and erase that exact occurrence.
 *
 *   3. Type 2 (Extract Maximum):
 *      Access the largest element using prev(s.end()).
 *      Output its value and erase that exact occurrence.
 *
 * Important Implementation Details:
 *   - Use multiset instead of set to preserve duplicate values.
 *   - s.begin() points to the minimum element.
 *   - s.end() points past the last element.
 *   - prev(s.end()) points to the maximum element.
 *   - Use s.erase(it) to remove exactly one occurrence
 *     without performing an additional lookup.
 *   - The problem guarantees that the multiset is non-empty
 *     when processing extraction queries.
 *
 * General Pattern:
 *   Dynamic Minimum/Maximum Maintenance:
 *   Use a multiset when both extremes of a dynamic collection
 *   must be accessed and removed efficiently.
 *
 * Complexity Analysis:
 *   Let K = N + Q be the maximum possible multiset size.
 *
 *   - Initialization: O(N log N)
 *   - Insertion: O(log K)
 *   - Extract Minimum: Amortized O(1)
 *   - Extract Maximum: Amortized O(1)
 *
 * Time Complexity: O((N + Q) log(N + Q))
 * Space Complexity: O(N + Q)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, Q; cin >> N >> Q;

    multiset<ll> s;
    for(ll i = 0; i < N; i++){
        ll x; cin >> x;
        s.insert(x);
    }
    while(Q--){
        ll type; cin >> type;
        
        if(type == 0){ // Add to multiset
            ll x; cin >> x;
            s.insert(x);
        }
        
        // S is guaranteed not to be empty when processing type 1 or 2
        else if(type == 1){ // min element
            auto it = s.begin();
            cout << *it << "\n";
            s.erase(it); // remove from S
        }

        else{ // max element
            auto it = s.end();
            it--;
            cout << *it << "\n";
            s.erase(it); // remove from S
        }
    }
}

