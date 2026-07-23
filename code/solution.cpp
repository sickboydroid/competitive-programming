#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;

#ifdef SICKBOY
#include "./libs/head.h"
#else
static const auto beforeMain = []() -> int {
  ios::sync_with_stdio(0);
  cin.tie(0);
  return 0;
}();
#endif

template <class T>
bool chmax(T& a, const T& b) {
  return a < b ? a = b, 1 : 0;
}
template <class T>
bool chmin(T& a, const T& b) {
  return a > b ? a = b, 1 : 0;
}

template <class... Args>
auto create(size_t n, Args&&... args) {
  if constexpr (sizeof...(args) == 1) {
    return vector(n, args...);
  } else {
    return vector(n, create(args...));
  }
}

template <typename T>
using max_pq = priority_queue<T>;
template <typename T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;
using namespace __gnu_pbds;

template <typename Key = int, typename Compare = std::less<Key>>
using ordered_set = tree<Key, null_type, Compare, rb_tree_tag, tree_order_statistics_node_update>;
template <typename Key = int, typename Compare = std::less_equal<Key>>
using ordered_multiset = tree<Key, null_type, Compare, rb_tree_tag, tree_order_statistics_node_update>;

using ll = long long;
using i32 = int;
using pii = array<int, 2>;
using pll = array<ll, 2>;
using tiii = array<int, 3>;
using tlll = array<ll, 3>;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vll = vector<ll>;
using vii = vector<pii>;
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define nl "\n"
#define popcount __builtin_popcount
#define popcountll __builtin_popcountll
#define pb push_back
#define eb emplace_back
const int MOD = 1e9 + 7;
const double EPS = 1e-6;
const int INF = 2e9;
const ll LINF = 2e18;
/*********************************************************/

int main() {
}
