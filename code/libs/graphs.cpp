void dijkstra(vector<vector<pii>>& graph, int start, vector<ll>& dist, vector<int>& parent) {
  int n = graph.size();
  dist.assign(n, LINF);
  parent.assign(n, -1);
  min_pq<pll> q;
  q.push({0, start});
  dist[start] = 0;
  while (!q.empty()) {
    auto [d, u] = q.top();
    q.pop();
    // if dist[u] != d then  we are sure that dist[u] < d (otherwise dist[u]
    // would have been set to d) it means we have already found a better path to
    // 'u' of len dist[u] after we pushed {d, u} to the queue
    if (dist[u] != d)
      continue;
    for (auto& [v, w] : graph[u]) {
      if (w + d >= dist[v])
        continue;
      dist[v] = w + d;
      parent[v] = u;
      q.push({w + d, v});
    }
  }
}

vector<int> restorePath(int e, vector<int>& parent) {
  int c = e;
  vector<int> path;
  while (c != -1) {
    path.push_back(c);
    c = parent[c];
  }
  reverse(all(path));
  return path;
}

int mod(int x, int n) {
  if (n == 0) {
    std::cout << "mod(int, int): n cannot be zero";
    return 0;
  }

  int r = x % n;
  if ((r < 0 && n > 0) || (r > 0 && n < 0))
    r += n;
  return r;
}

set<tiii> find_bridges(vector<vector<pii>> graph) {
  int n = graph.size();
  set<tiii> bridges;
  vector<bool> visited(n);
  vector<int> tin(n, -1), low(n, -1);
  int timer = 0;

  auto addBridge = [&](int v, int to, int w) {
    bridges.insert({v, to, w});
    bridges.insert({to, v, w});
  };

  function<void(int, int)> dfs = [&](int v, int p) {
    visited[v] = true;
    tin[v] = low[v] = timer++;
    bool parent_skipped = false;
    for (auto& [to, w] : graph[v]) {
      if (to == p && !parent_skipped) {
        parent_skipped = true;
        continue;
      }
      if (visited[to]) {
        low[v] = min(low[v], tin[to]);
      } else {
        dfs(to, v);
        low[v] = min(low[v], low[to]);
        if (low[to] > tin[v])
          addBridge(v, to, w);
      }
    }
  };

  for (int i = 0; i < n; ++i) {
    if (!visited[i])
      dfs(i, -1);
  }
  return bridges;
}

void bellmanFord(int s, int n, vector<tiii>& edges, vector<ll>& dist) {
  dist.assign(n, LINF);
  vector<int> parent(n, -1);
  dist[s] = 0;
  int x;
  // Runs for n phases; x remains -1 if no relaxation in nth phase (no negative
  // cycle)
  for (int i = 1; i <= n; i++) {
    x = -1;
    for (auto& [u, v, w] : edges) {
      if (dist[u] < LINF && dist[u] + w < dist[v]) {
        parent[v] = u;
        dist[v] = max(-LINF, dist[u] + w);
        x = v;
      }
    }
  }

  if (x == -1) {
    cout << "No reachable negative cycle from " << s << nl;
    return;
  }

  // Backtrack n times to ensure x is in the cycle
  for (int i = 0; i < n; i++)
    x = parent[x];

  // Reconstruct the cycle
  vector<int> negCycle;
  int y = x;
  for (int v = y;; v = parent[v]) {
    negCycle.push_back(v);
    if (v == y && negCycle.size() > 1)
      break;
  }
  reverse(all(negCycle));
  cout << "Negative cycle: " << negCycle << nl;
}

void kShotestPaths(vector<vector<pii>> graph, int start, int k, vector<vector<ll>>& dist) {
  const int n = graph.size();
  min_pq<pll> q;
  q.push({0, start});
  dist.resize(n);
  while (!q.empty()) {
    auto [d, u] = q.top();
    q.pop();
    if (dist[u].size() == k)
      continue;
    dist[u].push_back(d);
    for (auto& [v, w] : graph[u]) {
      if (dist[v].size() == k)
        continue;
      ll new_dist = d + w;
      q.push({new_dist, v});
    }
  }
}

/**
 * cycle find for undirected graphs where there are no self-loops or multiple
 * edges
 */
vector<int> findCycle(vector<vector<int>>& graph) {
  const int WHITE = 0, GRAY = 1, BLACK = 2;
  int n = graph.size();
  vector<bool> vis(n);
  vector<int> parent(n, -1);
  int cycleStart = -1, cycleEnd = -1;
  function<bool(int, int)> dfs = [&](int u, int p) {
    vis[u] = true;
    parent[u] = p;
    for (int& v : graph[u]) {
      if (v == p)
        continue;
      else if (vis[v]) {
        cycleStart = v;
        cycleEnd = u;
        return true;
      } else if (dfs(v, u)) {
        return true;
      }
    }
    return false;
  };

  for (int i = 0; i < n; i++) {
    if (!vis[i] && dfs(i, -1))
      break;
  }

  vector<int> cycle;
  if (cycleStart == -1)
    return cycle;
  cycle.push_back(cycleStart);
  for (int y = cycleEnd; y != cycleStart; y = parent[y]) {
    cycle.push_back(y);
  }
  cycle.push_back(cycleStart);
  reverse(all(cycle));
  return cycle;
}

/**
 * Cycle in directed graph when no multiple edges (by that i mean edges b/w u
 * and v with same direction) and self-loops
 * Nodes: 0...n-1
 */
vector<int> findCycle(vector<vector<int>>& graph) {
  const int WHITE = 0, GRAY = 1, BLACK = 2;
  int n = graph.size();
  vector<int> color(n, WHITE);
  vector<int> parent(n, -1);
  int cycleStart = -1, cycleEnd = -1;
  function<bool(int)> dfs = [&](int u) {
    color[u] = GRAY;
    for (int& v : graph[u]) {
      // if(v == u) continue; only if your graph has self loops
      if (color[v] == WHITE) {
        parent[v] = u;
        if (dfs(v))
          return true;
      } else if (color[v] == GRAY) {
        cycleStart = v;
        cycleEnd = u;
        return true;
      }
    }
    color[u] = BLACK;
    return false;
  };

  for (int i = 0; i < n; i++) {
    if (color[i] == WHITE && dfs(i))
      break;
  }

  vector<int> cycle;
  if (cycleStart == -1)
    return cycle;
  cycle.push_back(cycleStart);
  for (int y = cycleEnd; y != cycleStart; y = parent[y]) {
    cycle.push_back(y);
  }
  cycle.push_back(cycleStart);
  reverse(all(cycle));
  return cycle;
}

/**
 * @return true if the graph is a DAG, otherwise false
 */
bool getTopologicalOrdering(vector<vector<int>>& graph, vector<int>& topologicalOrder) {
  int n = graph.size();
  topologicalOrder.clear();
  topologicalOrder.reserve(n);
  vector<int> inDegree(n);

  for (int i = 0; i < n; i++) {
    for (int& v : graph[i])
      inDegree[v]++;
  }

  for (int i = 0; i < n; i++) {
    if (inDegree[i] == 0)
      topologicalOrder.push_back(i);
  }

  for (int i = 0; i < topologicalOrder.size(); i++) {
    for (int& v : graph[topologicalOrder[i]]) {
      inDegree[v]--;
      if (inDegree[v] == 0)
        topologicalOrder.push_back(v);
    }
  }

  if (topologicalOrder.size() != n)
    return false;
  return true;
}

/**
 * Single source longest path for DAG
 * If dist[u] = -INF, it implies that it cannot be reached from start
 */
void dagSSLP(vector<vector<int>>& graph, int start, vector<int>& dist, vector<int>& parent) {
  int n = graph.size();
  vector<int> order;
  getTopologicalOrdering(graph, order);
  dist.assign(n, -INF);
  parent.assign(n, -1);
  dist[start] = 1;
  parent[start] = -1;
  for (int i = start; i < n; i++) {
    int u = order[i];
    if (dist[u] == -INF)
      continue;
    for (int& v : graph[u]) {
      if (dist[u] + 1 > dist[v]) {
        parent[v] = u;
        dist[v] = dist[u] + 1;
      }
    }
  }
}

/**
 * Single source shortest path for DAG
 * If dist[u] = -INF, it implies that it cannot be reached from start
 */
void dagSSSP(vector<vector<int>>& graph, int start, vector<int>& dist, vector<int>& parent) {
  int n = graph.size();
  vector<int> order;
  getTopologicalOrdering(graph, order);
  dist.assign(n, INF);
  parent.assign(n, -1);
  dist[start] = 1;
  parent[start] = -1;
  for (int i = start; i < n; i++) {
    int u = order[i];
    if (dist[u] == INF)
      continue;
    for (int& v : graph[u]) {
      if (dist[u] + 1 < dist[v]) {
        parent[v] = u;
        dist[v] = dist[u] + 1;
      }
    }
  }
}

// Kosraju algorithm for finding SCCs
vector<vector<int>> getSCCs(vector<vector<int>>& graph, vector<vector<int>>& revGraph) {
  int n = graph.size();
  vector<int> order;
  order.reserve(n);
  vector<char> vis(n);
  auto dfsGetTout = [&](auto& self, int u) -> void {
    vis[u] = true;
    for (int& v : graph[u]) {
      if (vis[v])
        continue;
      self(self, v);
    }
    order.push_back(u);
  };

  for (int i = 0; i < n; i++) {
    if (vis[i])
      continue;
    dfsGetTout(dfsGetTout, i);
  }

  fill(all(vis), false);
  auto dfsGetComponentNodes = [&](auto& self, int u, vector<int>& component) -> void {
    vis[u] = true;
    component.push_back(u);
    for (int& v : revGraph[u]) {
      if (vis[v])
        continue;
      self(self, v, component);
    }
  };

  vector<vector<int>> components;
  for (int i = order.size() - 1; i >= 0; i--) {
    int u = order[i];
    if (vis[u])
      continue;
    vector<int> component;
    dfsGetComponentNodes(dfsGetComponentNodes, u, component);
    components.push_back(component);
  }
}
