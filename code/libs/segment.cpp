
template <typename M>
struct SegmentTree {
  vector<typename M::T> tree;
  int n;

  SegmentTree(int n) {
    n = 1 << log2Ceil(n);
  }

  SegmentTree(vi& arr) {
    int n = 1 << log2Ceil(sz(arr));
    int k = sz(arr);

    tree.assign(2 * n, M::identity());

    for (int i = n; i < 2 * n; i++) {
      if (i - n >= k)
        break;
      tree[i] = M::single(i - n, arr[i - n]);
    }

    for (int i = n - 1; i >= 1; i--)
      tree[i] = M::merge(tree[2 * i], tree[2 * i + 1]);
  }

  M::T query(int l, int r) {
    return query(l, r, 1, 0, n - 1);
  }

  void update(int idx, int val) {
    tree[n + idx] = M::single(idx, val);
    int cur = (n + idx) / 2;
    while (cur > 0) {
      tree[cur] = M::merge(tree[2 * cur], tree[2 * cur + 1]);
      cur = cur / 2;
    }
  }

 private:
  M::T query(int ql, int qr, int node, int l, int r) {
    if (ql > r || qr < l)
      return M::identity();
    if (ql <= l && r <= qr)
      return tree[node];
    int mid = (l + r) / 2;
    return M::merge(query(ql, qr, 2 * node, l, mid), query(ql, qr, 2 * node + 1, mid + 1, r));
  }

  int log2Ceil(int x) {
    if (x <= 1)
      return 0;
    return 32 - __builtin_clz(x - 1);
  }
};

struct Sum {
  using T = ll;
  inline static T merge(const T& left, const T& right) {
    return left + right;
  }
  inline static T identity() {
    return 0;
  }
  inline static T single(const int& i, const int& v) {
    return v;
  }
};
