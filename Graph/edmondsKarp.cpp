/* 
What Is Edmonds-Karp Algorithm?
Edmonds-Karp is a BFS-based implementation of the Ford-Fulkerson method for computing the maximum flow in a flow network. 
It repeatedly finds the shortest augmenting path (in terms of number of edges) from source s to sink t, and augments flow along that path.
-> guarantees polynomial time.

🧠 Use Cases
| Domain | Application | 
| Network flow | Bandwidth allocation | 
| Bipartite matching | Job assignment, stable matching | 
| Project planning | Resource scheduling | 
*/
#include <bits/stdc++.h>
using namespace std;

// T.C = O(VE^2)
// S.C = O(V + E) or O(V^2) -> if matrix consider...

// | Algorithm            | Residual Graph Storage            | Path Search Extra Space  | Total Space         |
// | -------------------- | --------------------------------- | ------------------------ | ------------------- |
// | Ford–Fulkerson (DFS) | `O(V²)` (matrix) or `O(E)` (list) | `O(V)` (stack/recursion) | `O(V²)` or `O(V+E)` |
// | Edmonds–Karp (BFS)   | `O(V²)` (matrix) or `O(E)` (list) | `O(V)` (queue)           | `O(V²)` or `O(V+E)` |



class EdmondsKarp{
private:
    int V;
    vector<vector<int>> capacity;
    vector<vector<int>> adj;
    
    int bfs(int s, int t, vector<int>& parent){
        fill(parent.begin() , parent.end(), -1);
        parent[s] = -2;
        queue<pair<int,int>> q; // {node, flow}
        q.push({s, INT_MAX});

        while(!q.empty()){
            int u = q.front().first;
            int flow = q.front().second;
            q.pop();

            for(int v : adj[u]){
                if(parent[v] == -1 && capacity[u][v] > 0){
                    parent[v] = u;
                    int new_flow = min(flow, capacity[u][v]);
                    if(v == t)
                        return new_flow;
                    q.push({v, new_flow});
                }
            }
        }
        return 0;
    }
public:
    EdmondsKarp(int v) :
        V(v), capacity(v, vector<int>(v, 0)), adj(v) {}

    void addEdge(int u, int v, int cap){
        adj[u].push_back(v);
        adj[v].push_back(u); // reverse edge for residual Graph
        capacity[u][v] += cap; // allow parallel edges
    }

    int maxFlow(int s, int t){
        int flow = 0;
        vector<int> parent(V);
        int new_flow;

        while((new_flow = bfs(s, t, parent))){
            flow += new_flow;
            int v = t;
            while(v != s){
                int u = parent[v];
                capacity[u][v] -= new_flow;
                capacity[v][u] += new_flow;
                v = u;
            }
        }
        return flow;
    }
};

int main() {
    EdmondsKarp flowNetwork(6);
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

    cout << "Maximum Flow: " << flowNetwork.maxFlow(0, 5) << "\n";
    return 0;
}