#pragma region About
/*  What Is Dinic’s Algorithm?
Dinic’s algorithm computes the maximum flow from a source s to a sink t in a directed graph with capacities on edges. It improves upon Ford-Fulkerson by using:
- Level Graph: Built using BFS to layer nodes by distance from s.
- Blocking Flow: Found using DFS — no more augmenting paths in the level graph.
- Repeated Phases: Rebuild level graph and find blocking flows until no more paths exist.

🧠 Use Cases
| Domain | Application | 
| Network routing | Max bandwidth between nodes | 
| Bipartite matching | Efficient matching in graphs | 
| Project scheduling | Flow-based resource allocation | 
| Image segmentation | Graph-cut methods in vision |  

Pseudocode: 
while (BFS_level_graph_exists()) {
    while (flow = send_flow_with_DFS(s, INF)) {
        total_flow += flow;
    }
}

Time Complexity
BFS = O(E).
DFS blocking flow = O(E) per augmentation.
There are at most O(V) levels.

So T.C = O(V^2 . E)

S.C = O(V + E) 

With optimizations (like “current edge” trick):
For unit capacities: 𝑂(min(𝑉^2/3,𝐸^1/2)⋅𝐸) (super fast).
In practice, much faster than Edmonds–Karp.
*/
#pragma endregion

#include <bits/stdc++.h>
using namespace std;

class Edge{
public:
    int to, rev;
    long long cap;
    Edge(int to, int rev, long long cap) : to(to), rev(rev), cap(cap) {}
};

class Dinic{
private:
    int V;
    vector<vector<Edge>> adj;
    vector<int> level;
    vector<int> ptr;

    bool bfs(int s, int t){
        level.assign(V, -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while(!q.empty()){
            int u = q.front(); q.pop();
            for(const Edge& e: adj[u]){
                if(e.cap > 0 && level[e.to] == -1){
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    long long dfs(int u, int t, long long flow){
        if(u == t || flow == 0) return flow;
        for(int &i = ptr[u]; i<adj[u].size(); ++i){
            Edge& e = adj[u][i];
            if(level[e.to] == level[u] + 1 && e.cap > 0){
                long long pushed = dfs(e.to, t, min(flow, e.cap));
                if(pushed > 0){
                    e.cap -= pushed;
                    adj[e.to][e.rev].cap += pushed;
                    return pushed;
                }
            }
        }
        return 0;
    }
public:
    Dinic(int v) : V(v), adj(v) {}

    void addEdge(int u, int v, long long cap){
        adj[u].emplace_back(v, adj[v].size(), cap);
        adj[v].emplace_back(u, adj[u].size() - 1, 0); // reverse edge
    }

    long long maxFlow(int s, int t){
        long long flow = 0;
        while(bfs(s, t)){
            ptr.assign(V, 0);
            while(long long pushed = dfs(s, t, numeric_limits<long long>::max())){
                flow += pushed;
            }
        }
        return flow;
    }
};

int main() {
    Dinic flowNetwork(6);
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

#pragma region DryRun
/* 
s --10--> a --4--> t
s --10--> b --6--> t
a --2--> b

Iteration 1:
BFS levels:
level[s]=0, level[a]=1, level[b]=1, level[t]=2.
Build level graph: only forward edges respected.
DFS tries sending:
s→a→t = 4 units
s→b→t = 6 units
Total = 10.
Now, blocking flow found (a→t full, b→t full).
Iteration 2:
BFS again → maybe no new path to t. Done.
Max flow = 10.

Dinic builds a level graph
BFS from s assigns levels:
level[v] = distance in edges from s.
In level graph, we only keep edges that go from lower level → higher level.
So, if s=0, a=1, b=2, t=3, then valid edges must go 0 → 1 → 2 → 3.
You cannot have an edge a → b if b is not one level higher than a.

Example 2 -->
0: source (s)
5: sink   (t)

Edges:
0→1 (16), 0→2 (13)
1→2 (10), 2→1 (4)
1→3 (12), 3→2 (9)
2→4 (14), 4→3 (7)
3→5 (20), 4→5 (4)
🔹 Step 1: First BFS (build level graph)
Start BFS from 0:
level[0] = 0
Neighbors:
1 → level[1] = 1
2 → level[2] = 1
From 1:
3 → level[3] = 2
From 2:
4 → level[4] = 2
From 3:
5 → level[5] = 3
From 4:
5 already has level → skip

✅ Levels:
0:0 , 1:1 , 2:1 , 3:2 , 4:2 , 5:3
🔹 Step 2: Build Level Graph
Keep only edges u→v where level[v] = level[u] + 1:
0→1 (ok, 0→1)
0→2 (ok, 0→1)
1→2 (bad, 1→1 → same level ❌)
2→1 (bad, 1→1 → same level ❌)
1→3 (ok, 1→2)
3→2 (bad, 2→1 ❌)
2→4 (ok, 1→2)
4→3 (bad, 2→2 ❌)
3→5 (ok, 2→3)
4→5 (ok, 2→3)

✅ Level Graph edges:
0→1 (16), 0→2 (13)
1→3 (12), 2→4 (14)
3→5 (20), 4→5 (4)
Notice how 1→2, 2→1, 3→2, 4→3 disappeared!
So “hanging” paths like 0→1→2→3→5 don’t even exist here.
🔹 Step 3: DFS Augmenting (Blocking Flow)
Path 1:
0→1→3→5
bottleneck = min(16, 12, 20) = 12
Push 12 flow.
Update residuals:
0→1 becomes 4, 1→3 becomes 0, 3→5 becomes 8.
Add reverse edges with +12 capacity.
Path 2:
0→2→4→5
bottleneck = min(13, 14, 4) = 4
Push 4 flow.
Update residuals:
0→2 becomes 9, 2→4 becomes 10, 4→5 becomes 0.
Add reverse edges with +4 capacity.
Path 3:
0→1→3→5 (again)
bottleneck = min(4, 0, 8) = 0 (dead path, blocked).
Path 4:
0→2→4→5
bottleneck = min(9, 10, 0) = 0 (dead).
✅ Blocking flow for this BFS layering = 16 units (12 + 4).
🔹 Step 4: Next BFS
Run BFS again with updated residuals:
From 0: reach 1 (cap=4), 2 (cap=9).
From 1:
can’t go to 3 (cap=0).
From 2:
can go to 4 (cap=10).
From 4:
can’t go to 5 (cap=0).
But → sink 5 is unreachable.
So BFS stops.
✅ Final Max Flow = 16
✨ Key insight:
Dinic only followed 0→1→3→5 and 0→2→4→5.
It never “hung” at useless detours like 1→2→1 or 3→2→1.
Because the level graph forbids side/back edges.
Blocking flow ensures no augmenting path remains in that BFS layer.
*/
#pragma endregion