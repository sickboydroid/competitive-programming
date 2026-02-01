# Range Queries

## Intro

- Not that the operation needs to be **associative** for all 4 things

1. Operation has inverse and the data is static, **static arrays**
   - Static arrays can answer queries in O(1)
2. Operation doesn't have inverse but data is static, **sparse table** or **segment tree**
   - Sparse table can also answer queries in O(1)
3. Operation doesn't have inverse and data is dynamic, **segment tree**
4. Operation has inverse and data is dynamic, **Fenwick tree** or **segment tree**
   - Segment tree and Fenwick tree both answer queries in `O(logn)` but support editing of data in `O(logn)` as well

| Data Structure            | Operation Properties                          | Data Mutability | Time Complexity (Query / Update / Build) |
| ------------------------- | --------------------------------------------- | --------------- | ---------------------------------------- |
| Prefix Sum / Static Array | Associative, Invertible (e.g sum)             | Static          | O(1) / N.A. / O(n)                       |
| Sparse Table              | Associative, Idempotent (e.g., min, max, gcd) | Static          | O(1) / N.A. (build: O(n log n))          |
| Fenwick Tree              | Associative, Invertible (e.g., sum)           | Dynamic         | O(log n) / O(log n) / O(n)               |
| Segment Tree              | Associative (all the things from above)       | Dynamic         | O(log n) / O(log n)                      |

- Idempotent Definition: Operation `f(a, b)` is idempotent on set `X` if for all `a` in `X`, `f(a, a) = a`
  - Thus `min(a, b)` and `gcd(a, b)` is idempotent while as `sum(a,b)` and `diff(a, b)` aren't
- It should noted that with some modifications, sparse table can answer non-idempotent queries as well but the time complexity will rise to `log2(n)` for each query (like in lcs). But as you can its better to use Fenwick then because you will get updates functionality as well
  - Similarlly Fenwick trees can be used in operations which are not invertible if you always start with `l = 0`

---

## Fenwick Tree range

- Also called **Binary Indexed Tree**
- Fenwick tree supports operations that are **associative** and **Invertible Operation**
  - By invertable, i mean it can be undone. Like `sum` (inverse is `subtraction`), `xor` (inverse is itself `(a^b)^b = a`). However `min/max` and `gcd` cannot be undone
  - In general an invertable operation `∘` is defined as operation for which if `c = a∘b` then there exists an operation or value `b^-1` such that `c∘b^-1 = a`
  - So this simple DS is only for a subset of problems that you can solve with segment trees
- Note that invertibility is required for querying arbitrary ranges like `[2, 5], [7, 100]` etc. However, if you are doing only prefix queries like `[1, r]` then invertibiliy is not required
  - See example of using FenwickTrees for `min/max` below
- These are generally more efficient as it uses `O(n)` space rather than `O(>2n)` space
- Time complexity of operations is same as segment tree
- ![Time complexity](image.png)
- Indexing starts from 1

  - Each odd position is responsible only for itself
  - Each power of 2 position (1, 2, 4, 8, 16...) is responsible for all the cells below it and including it
  - Responsibility range size is always a power of 2 (obv) like 1 2 4 8 etc
  - Responsibility size goes in following fashion
    - 1 2, 1 2 4, 1 2 4 8, 1 2 4 8 16, 1 2 4 8 16 32, 1 2 4 8 16 32 64 and so on

- One more thing is that you will never query two overlapping ranges. What that means is that every iteration of query loop will only ever visit non-overlapping ranges
  - Thus when you have a Fenwick Tree where you need to accumulate things (like sum, count of some sort), you would add the node values without worrying of over counting.

```cpp
/**
 * Normal Fenwick tree where operations are both invertible and associative
 * This type of tree supports range queries of type [l r]
 * All functions accept index 0-based
 */
struct FenwickTree {
  vector<int> bit;
  int size;
  FenwickTree(vector<int> nums) {
    size = nums.size() + 1;
    bit.resize(size);
    build(nums);
  }

  void build(vector<int> nums) {
    for (int i = 1; i < size; i++) {
      bit[i] += nums[i - 1];
      int parent = lsb(i) + i;
      if (parent < size) bit[parent] += bit[i];
    }
  }

  void pointUpdate(int i, int val) {
    int delta = val - query(i, i);
    add(i, delta);
  }

  /*
  The goal is to cont. jump to the next in whose range current index comes
  starting from the point where change is to be made.

  it can be proved that the next index j which contains i is `i + lsb(i)`. More
  formally, we can show that j - lsb(j) + 1 < i + 1 when j = i + lsb(i) (the lhs
  of inequality is lower bound of range of j)
   */
  void add(int i, int val) {
    i += 1;
    while (i < bit.size()) {
      bit[i] += val;
      i += lsb(i);
    }
  }

  void sub(int i, int val) { add(i, -val); }

  int query(int l, int r) { return prefixSum(r) - prefixSum(l - 1); }

  int prefixSum(int i) {
    i += 1;
    int sum = 0;
    while (i > 0) {
      sum += bit[i];
      i -= lsb(i);
    }
    return sum;
  }

  /* lsb(n) = biggest value of k st n|2^k i.e if you write prime
  factorization of n as 2^a * 3^b ... then 2^a is lsb(n)
  */
  int lsb(int n) {
    return n & -n;
  }
};
```

```cpp
/**
 * Modified Fenwick tree where operations are only associative that is partial ranges can be merged
 * but not invertible i.e you cannot get partial ranges from big ranges
 * This type of tree supports range queries of type [1, r]
 * All functions accept index 0-based
 */

/*
  indexing is 1 based
  for 0 query, return 0 always
  all functions accept 1 based index

  Returns max value in the prefix array
*/
struct FenwickTree {
  vector<int> bit;
  FenwickTree(int maxIdx) { bit.resize(maxIdx + 1); }

  void update(int num, int maxNum) {
    if (num == 0) return;
    int nxt = num;
    while (nxt < bit.size()) {
      if (bit[nxt] > maxNum) break;
      bit[nxt] = maxNum;
      nxt += lsb(nxt);
    }
  }

  int query(int r) {
    int prev = r;
    int res = 0;
    while (prev > 0) {
      res = max(res, bit[prev]);
      prev -= lsb(prev);
    }
    return res;
  }

  int lsb(int k) { return k & -k; }
};

```

## TODO

- range queries in Fenwick and segment trees

## Ordered Set

- All funs of set are provided by ordered_set like `insert`, `erase`, `upper_bound` etc

```cpp
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;

template<
    typename Key = int,
    typename Compare = std::less<Key>
>
using ordered_set = tree<
    Key,
    null_type,
    Compare,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

// Ordered Multiset (allows duplicates)
template<
    typename Key = int,
    typename Compare = std::less_equal<Key>
>
using ordered_multiset = tree<
    Key,
    null_type,
    Compare,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

s.insert(x);
s.erase(x);
s.lower_bound(x);
s.upper_bound(x);
s.size();
s.order_of_key(x); // number of elements < x (if less<int> used)
s.find_by_order(x); // iterator at xth index

```

## Sparse table

```cpp
const int MAXN = 2e5;
int bLog[MAXN + 1];

int log2(int x) {
  int pow = 0;
  while (x >>= 1)
    pow++;
  return pow;
}

void computeLogs() {
  bLog[1] = 0;
  for (int i = 2; i <= MAXN; i++)
    bLog[i] = bLog[i / 2] + 1;
}

struct SparseTable {
  vector<vector<int>> table;
  SparseTable(vector<int>& arr) {
    int n = arr.size();
    table.resize(n, vi(bLog[n] + 1, 0));

    // build table
    for (int j = 0; j <= bLog[n]; j++) {
      for (int i = 0; i + (1 << j) - 1 < n; i++) {
        if (j == 0)
          table[i][j] = arr[i];
        else
          table[i][j] = min(table[i][j - 1], table[i + (1 << (j - 1))][j - 1]);
      }
    }
  }

  int query(int l, int r) {
    int len = r - l + 1;
    return min(table[l][bLog[len]], table[r - (1 << bLog[len]) + 1][bLog[len]]);
  }
};
```
