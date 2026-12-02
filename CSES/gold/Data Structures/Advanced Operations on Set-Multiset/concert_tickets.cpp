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
 * Problem: Concert Tickets
 * Problem ID: CSES 1091
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Link: https://cses.fi/problemset/task/1091
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Sorted Sets
 *   - Multiset
 *   - Binary Search
 *   - STL Iterators
 *   - Dynamic Predecessor Queries
 *
 * Approach:
 *   Maintain a multiset containing all available ticket prices.
 *   For each customer with maximum acceptable price x, find
 *   the most expensive available ticket not exceeding x.
 *
 * Key Observation:
 *   upper_bound(x) returns an iterator pointing to the first
 *   element strictly greater than x.
 *
 *   Therefore, prev(upper_bound(x)) gives the largest
 *   available ticket price less than or equal to x,
 *   provided that such a ticket exists.
 *
 * Algorithm:
 *   1. Insert all ticket prices into a multiset.
 *   2. For each customer with maximum price x:
 *      - Find it = price.upper_bound(x).
 *      - If it == price.begin(), output -1.
 *      - Otherwise, decrement the iterator to obtain the
 *        most expensive affordable ticket.
 *      - Output its price and erase that exact occurrence.
 *
 * Important Implementation Details:
 *   - Use multiset instead of set to support duplicate prices.
 *   - Always check it != price.begin() before decrementing.
 *   - upper_bound(x) may return price.end(), which is valid
 *     to decrement when the multiset is non-empty.
 *   - Use price.erase(it) to remove exactly one occurrence
 *     without performing an additional lookup.
 *   - Maintain the multiset across all customer queries.
 *
 * General Pattern:
 *   Dynamic predecessor queries with deletions:
 *   Find the largest available element <= x, then remove it.
 *
 * Time Complexity: O((N + M) log N)
 * Space Complexity: O(N + M)
 *   - Can be reduced to O(N) by processing customers online.
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<ll> h(n), t(m);
    for(auto &x : h) cin >> x;
    for(auto &x : t) cin >> x;

    // use a multiset to store the price + fast query
    multiset<ll> price;
    for(ll i = 0; i < n; i++) price.insert(h[i]);

    // start finding closest price not exceeding the max price
    for(ll i = 0; i < m; i++){
        ll cur = t[i];

        // find max price
        auto it = price.upper_bound(cur);

        if(it == price.begin()){ // there is not any available prices
            cout << -1 << "\n";
            continue;
        }

        cout << *prev(it) << "\n";
        price.erase(prev(it)); // this ensure the price is only deleted per customer 
    }
}
