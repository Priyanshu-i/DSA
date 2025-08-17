#include <bits/stdc++.h>
using namespace std;
//Tarjan : to find strongly connected components (SCCs) in a directed graph, and it does so in linear time: O(V + E).

// T.C = O(V + E) Linear in nodes and edges
// - DFS traversal visits each node once → O(V)
// - Each edge is explored once → O(E)

//# also used in Articulatoin point(cut vertex), and Bridge Problem 

// S.C = O(V)

class Graph{
private:
    int V;
    vector<vector<int>> adj;
    vector<int> tin, low;
    vector<bool> onStack, visited;
    stack<int> st;
    int timer;
    vector<vector<int>> sccs;

    void dfs(int u){
        tin[u] = low[u] = timer++;
        visited[u] = true;
        st.push(u);
        onStack[u] = true;

        for(int v : adj[u]){
            if(!visited[v]){
                dfs(v);
                low[u] = min(low[u], low[v]);
            }else if(onStack[v]){
                low[u] = min(low[u], tin[v]);
            }
        }
        if(low[u] == tin[u]){
            vector<int> scc;
            while(true){
                int node = st.top(); st.pop();
                onStack[node] = false;
                scc.push_back(node);
                if(node == u) break;
            }
            sccs.push_back(scc);
        }
    }
public:
    Graph(int v) : V(v), adj(v), tin(v, -1), low(v, -1), onStack(v, false), visited(v, false), timer(0) {}

    void addEdge(int u, int v){
        adj[u].push_back(v);    //Directed
    }
    vector<vector<int>> findSCCs(){
        for(int i = 0; i<V; i++){
            if(!visited[i])
                dfs(i);
        }
        return sccs;
    }
};

int main(){
    Graph g(8);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    g.addEdge(3, 1);
    g.addEdge(3, 2);
    g.addEdge(3, 4);
    g.addEdge(4, 5);
    g.addEdge(5, 6);
    g.addEdge(6, 4);
    g.addEdge(6, 7);

    vector<vector<int>> sccs = g.findSCCs();
    cout << "Strongly Connected Components:\n";
    for (const auto& scc : sccs) {
        for (int node : scc)
            cout << node << " ";
        cout << "\n";
    }

    return 0;

}

#pragma region DryRun
/* 
## 🧩 Key Variables Explained
| Variable      | Meaning | Analogy | Role |
|---------------|---------|--------|------|
| `tin[u]`      | Time of first visit to node `u` | Timestamp when you enter a room | Helps track DFS order |
| `low[u]`      | Lowest `tin` reachable from `u` (including back edges) | Earliest ancestor `u` can reach | Detects SCC boundaries |
| `timer`       | Global counter for timestamps | Wall clock | Increments with each DFS visit |
| `onStack[u]`  | Is node `u` currently in the DFS stack? | Is `u` still in the current room chain? | Prevents revisiting finished SCCs |

---
## 🔍 Dry-Run Intuition

Let’s say we have this graph:

```
0 → 1 → 2 → 0   (Cycle)
3 → 1
```

### Step-by-step:

1. Start DFS at node `0`:
   - `tin[0] = low[0] = 0`, `timer = 1`
   - Push `0` to stack, mark `onStack[0] = true`

2. Visit `1`:
   - `tin[1] = low[1] = 1`, `timer = 2`
   - Push `1` to stack

3. Visit `2`:
   - `tin[2] = low[2] = 2`, `timer = 3`
   - Push `2` to stack

4. `2 → 0` is a **back edge** (0 is on stack):
   - Update `low[2] = min(2, tin[0]) = 0`

5. Backtrack:
   - `low[1] = min(1, low[2]) = 0`
   - `low[0] = min(0, low[1]) = 0`

6. Now `low[0] == tin[0]` → **SCC found**!
   - Pop `2`, `1`, `0` from stack → SCC = `{2, 1, 0}`

---

## 🧠 Why `low[u]` Is Powerful

It tells us:
- Whether a node can reach an **earlier ancestor** (via back edge)
- Whether a node is the **head of an SCC** (when `low[u] == tin[u]`)

---

## 🔒 Why `onStack[u]` Is Needed

Without it, we might:
- Mistakenly revisit nodes already assigned to an SCC
- Misinterpret back edges as tree edges

It ensures:
- We only consider **active paths** in the current DFS call chain


###% How to Transition from Tarjan’s SCC to Articulation Point
Step-by-step:
- Reuse your DFS framework:
- Keep tin, low, visited, and timer.
- Drop the stack:
- Articulation points don’t need to track full paths.
- Track parent-child relationships:
- Pass parent in DFS to avoid revisiting upward edges.
- Add logic for articulation detection:

if (low[v] >= tin[u] && parent != -1)
    isArticulation[u] = true;
- Handle root separately:

if (parent == -1 && children > 1)
    isArticulation[u] = true;

🧠 Intuition
- In SCC detection, you're grouping nodes that mutually reach each other.
- In articulation detection, you're spotting nodes whose removal breaks connectivity.

###% Bridge Logic:
    if (low[v] > tin[u])
    bridges.emplace_back(u, v);

    bridge detection code
    class Graph {
        private:
            int V;
            vector<vector<int>> adj;
            vector<int> tin, low;
            vector<bool> visited;
            int timer;
            vector<pair<int, int>> bridges;

            void dfs(int u, int parent) {
                visited[u] = true;
                tin[u] = low[u] = timer++;

                for (int v : adj[u]) {
                    if (v == parent) continue;

                    if (!visited[v]) {
                        dfs(v, u);
                        low[u] = min(low[u], low[v]);

                        if (low[v] > tin[u])
                            bridges.emplace_back(u, v);
                    } else {
                        low[u] = min(low[u], tin[v]);  // Back edge
                    }
                }
            }

        public:
            Graph(int v) : V(v), adj(v), tin(v, -1), low(v, -1), visited(v, false), timer(0) {}

            void addEdge(int u, int v) {
                adj[u].push_back(v);
                adj[v].push_back(u);  // Undirected graph
            }

            vector<pair<int, int>> findBridges() {
                for (int i = 0; i < V; ++i)
                    if (!visited[i])
                        dfs(i, -1);
                return bridges;
            }
        };
*/

#pragma endregion