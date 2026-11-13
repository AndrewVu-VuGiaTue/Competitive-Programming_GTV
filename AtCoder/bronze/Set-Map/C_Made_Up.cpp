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
 * Problem: C - Made Up
 * Contest: AtCoder Beginner Contest 202
 * Link: https://atcoder.jp/contests/abc202/tasks/abc202_c
 *
 * Topic: Sorting and Searching / Frequency Counting
 * Algorithm: Map + Contribution Counting
 *
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 *
 * Approach:
 * - Count the frequency of each value in array A.
 * - Fix an index j and calculate x = B[C[j]].
 * - Every occurrence of x in A forms a valid pair (i, j).
 * - Add freq[x] to the answer for each j.
 *
 * Key Insight:
 * Instead of checking all O(N^2) pairs, fix j and count
 * how many indices i satisfy A[i] = B[C[j]].
 *
 * Formula:
 * ans = sum(freq[B[C[j]]]) for j = 1..N
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll>a(n+1), b(n+1), c(n + 1);
    for(ll i = 1; i <= n; i++)cin >> a[i];
    for(ll i = 1; i <= n; i++)cin >> b[i];
    for(ll i = 1; i <= n; i++)cin >> c[i];
    //used map to count pairs
    map<ll,ll> mp;
    ll ans = 0;
    for(ll i = 1; i <= n; i++)mp[a[i]]++; //k number of same value is stored in mp
    for(ll i = 1; i <= n; i++)ans += mp[b[c[i]]]; //each valid j contribute k pairs
    cout << ans;
}
