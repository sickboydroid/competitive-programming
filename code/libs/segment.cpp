
/**************************NORMAL SEGMENT TREE**********************/
struct TreeNode {
  int sum;
  int len;
};

struct LazyNode {
  int val;
  bool operator==(const LazyNode& other) const {
    return val == other.val;
  }
};

struct SegmentTree {
  vector<TreeNode> tree;
  vector<LazyNode> lazy;
  int n;
  SegmentTree(vi& arr) {
    n = sz(arr);
    tree.assign(4 * n, id());
    lazy.assign(4 * n, tag());
    build(1, 0, n - 1, arr);
  }

  void build(int node, int l, int r, vi& arr) {
    if (l == r) {
      tree[node] = tree_node(arr[l], 1);
      return;
    }
    int mid = (l + r) >> 1;
    int left = node << 1, right = left | 1;
    build(left, l, mid, arr);
    build(right, mid + 1, r, arr);
    pull(node);
  }

  void rangeUpdate(int ql, int qr, int v) {
    LazyNode update = lazy_node(v);
    rangeUpdate(1, 0, n - 1, ql, qr, update);
  }

  int query(int ql, int qr) {
    return query(1, 0, n - 1, ql, qr).sum;
  }

  TreeNode query(int node, int l, int r, int ql, int qr) {
    if (l == ql && r == qr)  // complete overlap
      return tree[node];

    int left = node << 1;
    int right = left | 1;
    int mid = (l + r) >> 1;

    // you can put this at very but that would "Eager" Lazy Propagation
    // current node has all the updates, so if it completely covers range
    // you don't need to push updates down
    push(node);
    if (qr <= mid)  // all in left
      return query(left, l, mid, ql, qr);
    else if (ql > mid)  // all in right
      return query(right, mid + 1, r, ql, qr);
    else  // in both
      return merge(query(left, l, mid, ql, mid), query(right, mid + 1, r, mid + 1, qr));
  }

  void rangeUpdate(int node, int l, int r, int ql, int qr, const LazyNode& v) {
    if (l == ql && r == qr) {
      // Because we are doing pushing down only if we go exploring to the child
      // we might have some unpushed changes
      lazy[node] = compose(lazy[node], v);
      apply(tree[node], v);
      return;
    }
    int left = node << 1;
    int right = left | 1;
    int mid = (l + r) >> 1;
    push(node);
    if (qr <= mid) {
      rangeUpdate(left, l, mid, ql, qr, v);
    } else if (ql > mid) {
      rangeUpdate(right, mid + 1, r, ql, qr, v);
    } else {
      rangeUpdate(left, l, mid, ql, mid, v);
      rangeUpdate(right, mid + 1, r, mid + 1, qr, v);
    }
    pull(node);
  }

  void push(int node) {
    if (lazy[node] == tag())
      return;
    int left = node << 1;
    int right = left | 1;
    apply(tree[left], lazy[node]);
    apply(tree[right], lazy[node]);
    lazy[left] = compose(lazy[left], lazy[node]);
    lazy[right] = compose(lazy[right], lazy[node]);
    lazy[node] = tag();
  }

  void pull(int node) {
    int left = node << 1;
    int right = left | 1;
    tree[node] = merge(tree[left], tree[right]);
  }

  /****************MODIFY FUNCTIONS THAT ARE BELOW**************/
  TreeNode tree_node(int sum, int len) {
    return {.sum = sum, .len = len};
  }

  LazyNode lazy_node(int val) {
    return {.val = val};
  }
  TreeNode id() {
    return {.sum = 0, .len = 0};
  }

  LazyNode tag() {
    return {.val = -INF};
  }

  TreeNode merge(const TreeNode& left, const TreeNode& right) {
    return {.sum = left.sum + right.sum, .len = (left.len + right.len)};
  }

  void apply(TreeNode& node, const LazyNode& update) {
    node.sum = update.val * node.len;
  }

  LazyNode compose(const LazyNode& oldUpdate, const LazyNode& newUpdate) {
    return {.val = newUpdate.val};
  }
};

/**********************************PERSISTANT SEGMENT TREE**************************/
struct PersistantSegmentTree {
  struct Node {
    Node* left;
    Node* right;
    int val;
    Node(int val) : val(val), left(nullptr), right(nullptr) {
    }

    Node() : val(0), left(nullptr), right(nullptr) {
    }
  };

  int MAXV;
  vector<Node*> roots;
  PersistantSegmentTree(vi& arr, int maxv) {
    MAXV = maxv + 1;
    roots.assign(sz(arr) + 1, nullptr);
    roots[0] = buildEmptyTree(0, MAXV - 1);
    for (int i = 0; i < sz(arr); i++)
      roots[i + 1] = update(roots[i], 0, MAXV - 1, arr[i]);
  };

  PersistantSegmentTree(vi& arr) : PersistantSegmentTree(arr, *max_element(all(arr))) {
  }

  // if you don't call this, you will have to always check if you child exists or even if you are null pointer
  // in query and update
  Node* buildEmptyTree(int l, int r) {
    Node* cur = new Node();
    if (l == r)
      return cur;
    int mid = (l + r) / 2;
    cur->left = buildEmptyTree(l, mid);
    cur->right = buildEmptyTree(mid + 1, r);
    return cur;
  }

  Node* update(Node* cur, int l, int r, int e) {
    // before updating, create the cloned node
    Node* cloned = new Node(*cur);
    if (l == r) {
      cloned->val += 1;
      return cloned;
    }
    int mid = (l + r) >> 1;
    if (e <= mid)
      cloned->left = update(cloned->left, l, mid, e);
    else
      cloned->right = update(cloned->right, mid + 1, r, e);
    cloned->val += 1;  // freqs always increases by 1
    return cloned;
  }

  int query(int ql, int qr, int k) {
    return query(roots[ql], roots[qr + 1], 0, MAXV - 1, k);
  }

  // We need l, r only for knowing which value we arrived at. If we store in leaf nodes the value they represent
  // we can get rid of them as well
  int query(Node* prefL, Node* prefR, int l, int r, int k) {
    if (l == r)
      return l;
    int mid = (l + r) >> 1;
    int lCnt = prefR->left->val - prefL->left->val;
    if (lCnt >= k)
      return query(prefL->left, prefR->left, l, mid, k);
    else
      return query(prefL->right, prefR->right, mid + 1, r, k - lCnt);
  }
};
