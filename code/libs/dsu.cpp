struct DSU {
  vector<int> parent, size;
  int count;

  DSU(int n) : parent(vi(n)), size(vi(n, 1)), count(n) {
    iota(all(parent), 0);
  }

  bool unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y)
      return false;
    if (size[x] < size[y])
      swap(x, y);
    size[x] += size[y];
    parent[y] = x;
    count--;
    return true;
  }

  int getComponentCount() {
    return count;
  }

  int getComponentSize(int x) {
    return size[find(x)];
  }

  int find(int x) {
    int root = x;
    while (parent[root] != root)
      root = parent[root];
    while (x != root) {
      int nxt = parent[x];
      parent[x] = root;
      x = nxt;
    }
    return root;
  }

  bool areConnected(int x, int y) {
    return find(x) == find(y);
  }
}
