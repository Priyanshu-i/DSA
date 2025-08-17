/* 
Ford-Fulkerson computes the maximum flow from a source s to a sink t by repeatedly finding augmenting paths in the residual graph and pushing flow along them. 
It uses DFS or BFS to find paths, and updates capacities accordingly.
⚠️ If capacities are irrational (e.g., floating-point), Ford-Fulkerson may not terminate. For integer capacities, it’s guaranteed to finish.

🧠 Use Cases
| Domain | Application | 
| Network routing | Basic flow computation | 
| Resource allocation | Scheduling and planning | 
| Matching problems | Bipartite graphs | 
*/

//T.C = O(E x MaxFlow) DFS
//T.C = O(VE²) BFS
// ⚠️ Not polynomial if capacities are irrational — may not terminate.
//S.C = O(V²)

#include <bits/stdc++.h>
using namespace std;

class FordFulkerson{
private:
    int V;
    vector<vector<int>> capacity;
    vector<vector<int>> adj;

    /* 
    - ✅ Searches for a path from s to t where every edge has capacity[u][v] > 0.
    - ✅ Records the path using a parent[] array so we can backtrack and update flow.
    - ✅ Returns true if such a path exists — meaning we can push more flow */
    bool dfs(int u, int t, vector<bool> &visited, vector<int>&parent){
        visited[u] = true;
        if(u == t) return true;
        for(int v : adj[u]){
            if(!visited[v] && capacity[u][v] > 0){
                parent[v] = u;
                if(dfs(v, t, visited, parent)){
                    return true;
                }
            }
        }
        return false;
    }
public:
    FordFulkerson(int v) : V(v) , capacity(v, vector<int> (v, 0)), adj(v) {}

    void addEdge(int u, int v, int cap){
        adj[u].push_back(v);
        adj[v].push_back(u);  // reverse edge for residual graph
        //Residual Edges exist to 'undo' bad augmenting paths with don't lead to max flow.
        capacity[u][v] += cap; // allow parallel edges
    }

    int maxFlow(int s, int t){
        int flow = 0;
        vector<int> parent(V);

        while(true){
            vector<bool> visited(V, false);
            fill(parent.begin(), parent.end(), -1);
            
            //actively tracing a path along which positive residual capacity exists.
            if(!dfs(s, t, visited, parent))
                break;

            int path_flow = INT_MAX;
            for(int v = t; v != s; v = parent[v]){
                int u = parent[v];
                path_flow = min(path_flow, capacity[u][v]); //Bottleneck of path (smallest weighted edge)
            }

            // capacity[u][v] = forward residual capacity.
            // capacity[v][u] = backward residual capacity.

            for(int v = t; v != s; v = parent[v]){
                int u = parent[v];
                capacity[u][v] -= path_flow; // reduce forward residual capacity
                capacity[v][u] += path_flow; // increase backward residual capacity
            }

            flow += path_flow;  // summing the bottleneck values is maxFlow.
        }
        return flow;
    }
};

int main() {
    FordFulkerson flowNetwork(6);
    flowNetwork.addEdge(0, 1, 16);
    flowNetwork.addEdge(0, 2, 13);
    flowNetwork.addEdge(1, 2, 10);
    flowNetwork.addEdge(2, 1, 4);
    flowNetwork.addEdge(1, 3, 12);
    flowNetwork.addEdge(3, 2, 9);
    flowNetwork.addEdge(2, 4, 14);
    flowNetwork.addEdge(4, 3, 7);
    flowNetwork.addEdge(3, 5, 20);
    flowNetwork.addEdge(4, 5, 4);

    std::cout << "Maximum Flow: " << flowNetwork.maxFlow(0, 5) << "\n";
    return 0;
}

/* 
Example Graph
s → a → t
Capacity(s → a) = 10
Capacity(a → t) = 5
🔹 Step 0: Initial Residual Graph
capacity[s][a] = 10
capacity[a][t] = 5
All reverse edges are 0 initially:
capacity[a][s] = 0
capacity[t][a] = 0
🔹 Step 1: Find path (s → a → t)
Path: s → a → t
Bottleneck:
path_flow = min(10, 5) = 5
🔹 Step 2: Update residual graph
For each edge u → v in path:
Edge s → a:
capacity[s][a] -= 5   // 10 - 5 = 5
capacity[a][s] += 5   // 0 + 5 = 5
Now:
Forward: s → a has 5 left.
Backward: a → s has 5 (undo option).
Edge a → t:
capacity[a][t] -= 5   // 5 - 5 = 0
capacity[t][a] += 5   // 0 + 5 = 5
Now:
Forward: a → t is 0 (full).
Backward: t → a has 5 (undo option).
🔹 Step 3: Residual Graph After Update
Forward edges:
s → a : 5
a → t : 0   (full)
Backward edges:
a → s : 5   (can cancel 5)
t → a : 5   (can cancel 5)
💡 Intuition
We pushed 5 units along s → a → t.
capacity[u][v] shrank = less forward room.
capacity[v][u] grew = you now have the option to undo/re-route those 5 units later if a better path shows up.
👉 So yes:
capacity[u][v] = how much more you can push forward.
capacity[v][u] = how much you can cancel (back edge).

####
we are correcting s -> a -> t, initially we are flowing 10 units, but only 5 goes to t, 
then realize that the network downstream can only accept 5, so the extra 5 was an illusion. 
this thing make our data exact (not greedy decision), correcting it from 10 to 5, 
will give chance to other paths to compete, if their exact flow is more than 5, 
then they will consider as answer, means we are correcting so as to leave no fake confidence that we send 10,
we actually send 5. means getting safe from only greedy to actual.
####

If I put it in one line:
Ford–Fulkerson without back edges = greedy guesser.
With back edges = greedy guesser that can correct itself to truth.

####
if backedges do some edge flow = 0, means that is not optimal, 
(it means for max flow this edge should not be use, 
or when we do maxFlow then no flow came from this edge naturally. as shown by backedges, by finding it 0) 
and if backedges != 0, 
then also it have correct something (make him show reality, instead of greedy)
Tiny caveat:
It does not mean the edge was “useless” globally. Sometimes an edge may temporarily carry flow to allow rerouting later. But in the final solution, if flow=0, then indeed it is not part of the optimal flow.
####

Step 0: Initial capacities
s → a = 10
a → t = 10
s → b = 10
b → t = 10
a → b = 10
Residual graph = same as original (no flow yet).
Step 1: First greedy path (bad choice)
Suppose BFS/DFS picks s → a → b → t.
Bottleneck = min(10, 10, 10) = 10.
Push 10 units along that path.
Now:
s → a = 0, a → b = 0, b → t = 0 (used up).
Back edges appear:
a → s = 10, b → a = 10, t → b = 10.
Current flow = 10.
Step 2: Next augmenting path
Try s → b → t:
But b → t = 0 (full). Blocked.
Try s → a → t:
But s → a = 0 (full). Blocked.
👉 Looks like we’re stuck at 10.
But we know max flow should be 20 (10 via a→t, 10 via b→t).
Step 3: Back edges to the rescue
Residual graph has:
b → a = 10 (back edge from the earlier mistake).
So now we can find path:s → b → a (backwards) → t
Bottleneck = min(10, 10, 10) = 10.
What does “b → a backwards” mean?
→ Cancel 10 units from a → b.
→ Reduce flow on a → b and b → t.
→ Free up capacity for a → t.
Step 4: After correction
Cancel old path flow (via back edge).
Push that 10 directly a → t.
Now we have:
s → a = 10
a → t = 10
s → b = 10
b → t = 10
Total flow = 20 ✅ (maximum).

So why do we later undo it?
Because although the flow is valid, it is not optimal.
After using s → a → b → t, we get only total flow = 10.
But we could have achieved 20 (by splitting into s → a → t and s → b → t).
The algorithm doesn’t know the best path ahead of time —
it just takes whatever augmenting path is available (greedy).
👉 That’s why the back edge exists:
so that if later we discover a better option,
we can “undo and reroute” without breaking conservation.
*/