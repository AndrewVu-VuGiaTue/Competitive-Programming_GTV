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
 * Problem: Walking in Manhattan
 * Contest: USACO 2024 January - Gold, Problem 1
 * Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1377
 * Topic: Binary Search, Parity, Simulation, Coordinate Compression
 * Difficulty: Gold
 *
 * Approach:
 * 1. Sort horizontal (H) and vertical (V) roads.
 * 2. Use parity to determine the direction at each intersection.
 * 3. Compress consecutive roads having the same parity.
 * 4. Partition roads by parity for efficient upper_bound queries.
 * 5. Normalize each cow's initial state using at most 4 turns.
 * 6. Apply last_true binary search to find the farthest reachable
 *    intersection in the compressed road sequences.
 * 7. Simulate the remaining distance to obtain the final position.
 *
 * Key Observations:
 * - Since cows only move North or East:
 *      t = (x - x0) + (y - y0)
 * - Turning North -> East requires odd time:
 *      parity(H) = (x0 + y0) % 2 ^ (x & 1) ^ 1
 * - Turning East -> North requires even time:
 *      parity(V) = (x0 + y0) % 2 ^ (y & 1)
 * - Consecutive turning roads of the same orientation
 *   must have alternating parity.
 * - Reachable distance is monotonic, enabling binary search.
 *
 * Time Complexity: O(N log N + Q log N)
 * Space Complexity: O(N + Q)
 *
 * Language: C++17
 */

// struct Cow for storage
struct Cow{
    ll x, y, d;
};
// last_true template
template<typename F>
ll last_true(ll lo, ll hi, F f){
    while(lo < hi){
        ll  mid = lo + (hi - lo + 1) / 2;
        if(f(mid))lo = mid;
        else hi = mid - 1;
    }
    return lo;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, Q; cin >> N >> Q;
    vector<ll> V, H;
    for(ll i = 0; i < N; i++){
        char c; cin >> c;
        ll road; cin >> road;
        if(c == 'V')V.push_back(road);
        else H.push_back(road);
    }
    vector<Cow>cow(Q);
    for(ll i = 0; i < Q; i++)cin >> cow[i].x >> cow[i].y >> cow[i].d;
    // Insight 1: If current position is x, y, and initial position is x0, y0
    // -> time passed: t = (x - x0) + (y - y0) (~1 unit/second vertically or horizontally)
    
    // Insight 2: When changing from V[i] to V[j] and still going in the same direction (V)
    // -> V[j] must have different parity compared to V[i]
    // For example: At t odd -> take a step horizontally -> t even (now)-> take a step vertically (keeping the same direction)
    // 4 -> 5 | 5 -> 6| ... This is similar in H[i]

    // Insight 3: For distance d travelled (also time t) -> d = (x - x0) + (y - y0)
    // As x, y only increase -> d is only increasing -> monotonic predicate -> use binary search
    // Specifically, use last_true to search farthest distance a cow can go as long as distance <= d (of the cow)
    // last_true on the index of two array H, V with xk and yk 

    //sort 2 array for Binary Search
    sort(H.begin(), H.end());
    sort(V.begin(), V.end());

    // Compressed vector, store only the odd or even (closest) for processing intersection
    auto compressed = [&](const vector<ll> &a){
        vector<ll> res;
        for(auto x : a){
            if(res.empty() || res.back() % 2 != x % 2)res.push_back(x);
        }
        return res;
    };
    vector<ll> Hc = compressed(H), Vc = compressed(V);

    // Lambda function to give the furthest distance a cow can go given its inital state in compressed vector
    // k means the maximum intersection a cow could make
    auto furthest = [&](ll k, ll x, ll y, ll v, ll h, ll d){
        // k is the number of intersection a cow could make
        // v, h means the current intersection index of the cow
        // go east first -> need a way to standardize the initial state of a cow to a state of compress that goes east first
        ll v1 = v + (k + 1) / 2, h1 = h + k / 2; // go east first -> vertical increases first (+1)

        if(v1 >= (ll)Vc.size() || h1 >= (ll)Hc.size())return false;

        ll dist = (Vc[v1] - x) + (Hc[h1] - y);
        return dist <= d; // d is the maximum distance left of the cow could make
    };
    // Divide H, V into different parity vector
    vector<vector<ll>> Hp(2), Vp(2);
    for(auto x : H)Hp[x%2].push_back(x);
    for(auto x : V) Vp[x%2].push_back(x);

    for(ll i = 0; i < Q; i++){
        ll x = cow[i].x; 
        ll y = cow[i].y;
        ll d = cow[i].d;
        ll p = (x + y) & 1; // check parity
        // at t = 0, if a cow belongs to any vertical, it goes vertical first
        // if not belonging to any -> belonging to east -> go east first -> check the existence of x in V 
        ll north = binary_search(V.begin(), V.end(), x);

        // check if the current cow position is ready for intersection - binary search
        auto ready = [&](){
            return !north && binary_search(Vc.begin(), Vc.end(), x) && binary_search(Hc.begin(), Hc.end(), y);
        };
        // maximum of 4 times to preprocess the initial state to a valid first compressed state of a cow
        // worst case is 2 times east and 2 times north. Standardizing into the first valid compressed state to go east first
        bool finished = false;
        for(ll j = 0; j < 4 && !ready(); j++){
            if(north){ // go north first
                // North -> East standardization
                // -> Need odd -> (x + h - x0 - y0) mod 2 = 1 (h is the horizontal road > y appearing first)
                // -> h mod 2 = (x0 + y0) mod 2 - x mod 2 + 1 mod2 = p xor (x & 1) xor 1 mod 2
                ll parity = p ^ (x & 1) ^ 1; 
                auto &a = Hp[parity];
                auto it = upper_bound(a.begin(), a.end(), y);
                if(it == a.end() || *it - y >= d){ //finish before reaching compressed state
                    y += d; 
                    finished = true;
                    break;
                }
                d -= *it - y;
                y = *it;
                north = false;
            }
            else{
                // East -> North
                // -> Need even -> (v + y - x0 - y0) mod 2 = 0 -> v mod2 = p xor (y & 1)
                ll parity = p ^ (y & 1);
                auto &a = Vp[parity];
                auto it = upper_bound(a.begin(), a.end(), x);
                if(it == a.end() || *it - x >= d){
                    x += d;
                    finished = true;
                    break;
                }
                d -= *it - x;
                x = *it;
                north = true;
            }
        }
        if(finished){
            cout << x << " " << y << "\n";
            continue;
        }
        // Now x belongs to Vc, y belongs to Hc
        // Current direction is East
        auto v = lower_bound(Vc.begin(), Vc.end(), x) - Vc.begin();
        auto h = lower_bound(Hc.begin(), Hc.end(), y) - Hc.begin();
        
        ll k = last_true(0, (ll)Vc.size() + (ll)Hc.size(), [&](ll k){
            return furthest(k, x, y, v, h, d);
        });
        // Update current position and d
        ll v1 = v + (k + 1) / 2, h1 = h + k / 2;
        ll dist = (Vc[v1] - x) + (Hc[h1] - y);
        d -= dist;
        x = Vc[v1]; y = Hc[h1];
        if(d == 0){
            cout << x << " " << y << "\n";
        }
        else{
            if(k % 2 == 0){ // go east in the last
                x += d;
                cout << x << " " << y << "\n";
            }
            else{
                y += d; // go north in the last
                cout << x << " " << y << "\n";
            }
        }
    }
}
