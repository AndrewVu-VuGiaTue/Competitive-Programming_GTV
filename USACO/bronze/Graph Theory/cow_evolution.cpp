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
 * Problem: Cow Evolution
 * Contest: USACO 2019 US Open - Bronze, Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=941
 *
 * Topics:
 *   - Graph Theory / Tree Properties
 *   - Set Theory / Laminar Set Family
 *   - Bitmask / Bitwise Operations
 *   - Brute Force / Pairwise Checking
 *
 * Key Observation:
 *   Each trait must originate on exactly one edge of
 *   the evolutionary tree and is inherited by all
 *   descendant cows.
 *
 *   Let S(A) be the set of cows possessing trait A.
 *
 *   For any two traits A and B, their sets must satisfy:
 *     1. S(A) ∩ S(B) = empty
 *     2. S(A) is a subset of S(B)
 *     3. S(B) is a subset of S(A)
 *
 *   These conditions define a Laminar Set Family.
 *
 *   A proper evolutionary tree exists if and only if
 *   the family of trait sets is laminar.
 *
 * Approach:
 *   1. Represent each trait using a bitmask.
 *      Bit i is set if cow i possesses that trait.
 *
 *   2. Build a mapping:
 *        trait -> bitmask of cows possessing it.
 *
 *   3. Check every pair of trait masks A and B.
 *
 *   4. Compute:
 *        intersection = A & B
 *
 *   5. If intersection != 0 and intersection != A
 *      and intersection != B, neither set contains
 *      the other despite their nonempty intersection.
 *      This violates the laminar property.
 *
 *   6. Output "no" if any pair violates the property,
 *      otherwise output "yes".
 *
 * Complexity:
 *   N = Number of cow subpopulations (N <= 25)
 *   K = Maximum traits per cow (K <= 25)
 *   M = Number of distinct traits (M <= N*K)
 *
 *   Time:  O(N*K*log(M) + M^2)
 *   Space: O(M)
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("evolution.in", "r", stdin);
    freopen("evolution.out", "w", stdout);
    ll n; cin >> n;
    // Pattern n, k small. A single feature can belong to more than 1 cow -> bitmask turned on if cow i has that feature
    map<string, ll> mp; //using bitmask to denote if cow i has feature i, the bit i is turned on
    // n <= 25 -> 32 bit is enough to represent for all of the cows
    // N * K * log(NK) 
    for(ll i = 0; i < n; i++){
        ll k; cin >> k;
        for(ll j = 0; j < k; j++){
            string feat; cin >> feat;
            mp[feat] |= (1LL << i); // turn on bit i of the feature k to represent cow i has that feature 
        }
    }
    vector<ll> mask;
    for(auto &[feat, msk] : mp)mask.push_back(msk);
    ll m = mask.size(); // m <= 625 (N * K) in worst case
    for(ll i = 0; i < m; i++){
        for(ll j = i + 1; j < m; j++){
            // Laminar Set Family
            ll intersection = mask[i] & mask[j];
            // if intersection != 0 -> there is a cow possessing both features
            // if intersection != mask[i] and [j] -> joint must be i or j because it inherits the property of A or B
            if(intersection != 0 && intersection != mask[i] && intersection != mask[j]){
                cout << "no";
                return 0;
            }
        }
    }
    cout << "yes";
}
