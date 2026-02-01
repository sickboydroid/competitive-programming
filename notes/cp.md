# Graphs

## Basics

- **Length of path** from one node to another is the **number of edges** in that path
- A path is **simple** if each node appears at most once in the path.
- A path is **cycle** if it starts and ends with the same node
- A graph is **connected** if there is a path b/w any two nodes
  - Connected parts of a graph are called **components**
- A **tree** is a connected graph with **n nodes** and **n-1 edges**.
  > (I am talking about undirected things here)
  > Even the definition i gave is valid only for undirected graphs
  - You can use above definition for _undirected graphs_ and show whether or not they are trees
  - There is a unique path between any two nodes of a tree. In other words, multiple paths in a graph arise from cycles. Multiple paths <=> Cycles in graph.
- Weights are often treated as lengths of edges and hence in weighted graphs, _shortest path_ is the path with minimal weight
- Two nodes are **Neighbors** or **Adjacent** if there is an edge b/w them. The **degree** (= **indegree** + **outdegree**)of a node is the number of its neighbors. Sum of degrees of a graph is always $2m$
  - **Regular Graph**: all nodes have constant degree
  - **Complete Graph:** all nodes have `n-1` degree i.e it contains all possible edges b/w the nodes
  - **Simple Graph**: No multiple edges b/w two nodes and no edge starts and ends at the same node
- A graph is **bipartite** if it is possible to color it using two colors. It turns out that a graph is bipartite exactly when it does not contain a cycle with an odd number of edges.
- Different type of paths in graph:
  - Note that for some authors, `trail = path` and `simple path` is the one with unique edges and vertices

| Traverse Type           | Edges Repeat | Vertices Repeat | Misc        |
| ----------------------- | ------------ | --------------- | ----------- |
| Walk                    | Yes          | Yes             |             |
| Trail                   | No           | Yes             |             |
| Path                    | No           | No              |             |
| Circuit (Special Trail) | No           | Yes             | Start = End |
| Cycle (Special Path)    | No           | No              | Start = End |

## Representation

### Adjacency List

- You can efficiently find nbrs of a given node

### Adjacency Matrix

- You can efficiently check if there is an edge b/w two nodes

### Edge List

- When you have to process all edges and you don't need to know if there is an edge b/w two given nodes. Edge list: `vector<pair<int, int>> edges;`

## Traversal

### DFS

- TC: O(n + m)
- Follows a single path in the graph as long as it finds new nodes

### BFS

- TC: O(n + m)
- Visits nodes in increasing order of their distance from the starting node
- **Note:** Its more efficient to both mark and check the node as visited while pushing it to queue rather than when poping from queuing

```cpp
queue<int> q;
bool vis[N];
int dist[N];
vis[x] = true;
dist[x] = 0
q.push(x);
while(!q.empty()) {
	int v = q.front(); q.pop();
	for(int u : adj[v]) {
		if(vis[u]) continue;
		vis[u] = true;
		dist[u] = dist[v] + 1;
		q.push(u);
	}
}
```

## Applications

We are assuming graph to be undirected

### Connectivity

Definition: A graph is connected if there is path b/w any two nodes.

### Cycles

**Method 1**: A graph has a cycle if during its traversal we find a node (other than previous node) whose neighbor has already been visited

**Method 2**: If a component contains `c` nodes and no cycles, it must contain `c-1` edges (i.e its a tree). If there are edges `> c-1` then the component surely contains a cycle

Again remember above things are for undirected graph

## Algorithms

### Edge Classification

Watch: https://www.youtube.com/watch?v=AfSk24UTFS8&t=1180s

- **Directed Graph:**

  - **Tree edge**: Edge explored when you visit a new vertex
  - **Forward edge**: An edge from ancestor to child. Explored when you visit a node which is already visited (completed)
  - **Backward edge** (or back edge): An edge from child to ancestor. Explored when you visit a node that is currently being explored. In other words, this node is currently in your dfs tree.
  - **Cross edge**: Edges other than above three edges. Also explored like forward edge.
    - How to make distinction b/w forward and cross edge?
      - Using timer. When you start visiting a node, you store the time of visiting. When you see a node that is completely visited and your visiting time < visiting time of that node then you can be sure that someone of your descendent has visited it and thus is your descendent. otherwise its a cross edge.

- **Undirected Graph:**
  - Tree Edges
  - Backward edges
    - There are no **forward edges** because any edge that could have been forward would already be marked as backward edge by the child
    - There are no **cross edges** because any edge that could have been cross would also already be marked as tree edge. (see video if you want examples)

```cpp
int main() {
  int n;
  vector<vector<int>> graph(n);

  const int WHITE = 0 /*unvisited*/, GRAY = 1 /*visiting*/, BLACK = 2 /*visited*/;
  vector<int> color(n, WHITE);
  vector<int> discoverTime(n, -1);
  int time = 0;
  function<void(int)> classifyEdges = [&](int u) {
    color[u] = GRAY;
    discoverTime[u] = ++time;
    for (int& v : graph[u]) {
	  // if(v == p) continue; // for undirected graphs
      if (color[v] == WHITE) {
        cout << "Tree: " << u << ", " << v << nl;
        classifyEdges(v);
      } else if (color[v] == GRAY) {
        cout << "Back: " << u << ", " << v << " (cycle)" << nl;
      } else if (color[v] == BLACK) {
        if (discoverTime[u] < discoverTime[v]) {
          // it is my descendent as it was explored by one of my child as its
          // discoveryTime is after me
          cout << "Forward: " << u << ", " << v << nl;
        } else {
          cout << "Cross: " << u << ", " << v << nl;
        }
      }
    }
    color[u] = BLACK;
  };

  // Handle disconnected graphs
  for (int i = 0; i < n; i++) {
    if (color[i] == WHITE) {
      classifyEdges(i);
    }
  }
}
```

### Connected Components

- For undirected graphs

```cpp
void getConnectedComponents(vector<vector<int>> graph) {
  const int n = graph.size();
  vector<int> component(n);    // component[node] = id, if id = 0 then not vis
  vector<int> componentRoots;  // all components representative elements

  // dfs
  function<void(int, int)> mark_component = [&](int node, int id) {
    if (component[node] != 0)
      return;
    component[node] = id;
    for (int nbr : graph[node]) mark_component(nbr, id);
  };

  for (int i = 0; i < n; i++) {
    if (component[i] == 0) {
      componentRoots.push_back(i);
      mark_component(i, i);
    }
  }
}
```

### Bridges

A bridge is defined as an edge which when removed increases the number of connected components in the graph

### Bellman Ford

- If `s` to any node `v`, the length of shortest path is `k` (i.e k edges or total of k+1 nodes) then its shortest path will be found in the `kth` phase. Since the length of longest shortest path can be `n-1` thus after `n-1th` phase we will have found all shortest paths from `s`
- In negative cycles, all nodes in cycle as well as nodes reachable from the cycle have path lengths of -Infinity
- To detect negative cycles reachable from `s`, run algo for `n-1` phases and then run the algorithm for one more phase. if in this phase you can do a relaxation, there is a negative weight cycle.

### Strongly Connected Component

- SCC only for SCC
- **Kosarju's Algorithm:**

### Topological Sort

- A topological sorting of a directed graph is defined as an ordering of nodes such that if there is a path from node `a` to `b`, then `a` appears before `b` in the ordering
- It can be only be defined in DAG
- It is the order of vertices so that all edges point from lower order to higher order
- Method 1: Run dfs, output the reverse order of finishing times of vertices i.e the one that finishes first goes first and so on

## Directed Graphs

- Our focus is on following two types. We can design efficient algorithms that are based
  on the special properties of these two graphs. - **Acyclic graphs** (DAGs) - **Successor graphs** or **Functional Graph**: Outdegree of each node is 1 i.e each node has a unique successor

### Topological sorting

- SSSP for all cases can be solved in `O(V+E)` (faster than Dijkstra's) - Find any topological ordering of graph, then in that order start relaxing the edges of each node

### Dynamic Programming

- If a directed graph is **acyclic**, DP can be applied to it. Thus we can find following things concerning paths from a starting to an ending node efficiently:
  - Number of paths, shortest/longest path, min/max number of edges in a path, nodes that appear certainly in any path etc.

### Successor Graphs

- Each node has outdegree 1 and thus has a unique succssor i.e we can define function `succ(x,k)` to give unique successor of node `x` after travelling `k` steps
  - Naive: `succ(x,k)` can be calculated in `O(k)`
  - Optimised: it can be calculated in `O(logk)`

## Connectivity

- **Connected components**: (Undirected graph)
- **Strongly connected component:** (Directed graph) [A really nice article on cp-algorithms](https://cp-algorithms.com/graph/strongly-connected-components.html)
  - A **condensation graph** is a directed graph where each vertex represents a strongly connected component of the original graph.
    - There is a directed edge from one SCC to another if there was at least one such edge between their vertices in the original graph.
    - Multiple edges between two SCCs (which will always be in the same direction) are collapsed into a single edge.
    - The condensation graph is a Directed Acyclic Graph (DAG). This property enables the use of dynamic programming and other DAG-based algorithms on the SCC level.

## Binary Lifting

- In functional graphs, it answers `kth` successor of a node in `logk`
- In trees, it answers LCA in `logh` (where `h` is height of tree)
