#include <bits/stdc++.h>
using namespace std;

//T.C = O(V + E)
//S.C = O(V + E)

class Graph{
    int V;
    vector<vector<int>> adj;

public:
    Graph(int V) : V(V), adj(V) {
        cout << "Graph created with " << V << " vertices\n";
    }

    void addEdge(int u, int v){
        adj[u].push_back(v);
    }

    void topologicalSort(){
        vector<int> in_degree(V, 0);

        // 1. Compute in-degree
        for(int u = 0; u<V; u++){
            for(int v : adj[u]){
                in_degree[v]++;
            }
        }

        // 2. Initialize queue with nodes of In-degree 0
        queue<int> q;
        for(int i = 0; i<V; i++){
            if(in_degree[i] == 0)
                q.push(i);
        }

        // 3. Process nodes in BFS manner
        vector<int> topo_order;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            topo_order.push_back(u);

            for(int v : adj[u]){
                if(--in_degree[v] == 0)
                    q.push(v);
            }
        }

        // 4. Check for cycle
        if(topo_order.size() != V){
            cout<<"Graph contain a cycle. Topological Sort not possible\n";
        }else{
            for(int node : topo_order)
                cout<<node<<" ";
            cout<<endl;
        }
    }
};

int main(){
    Graph g(6);
    g.addEdge(5, 0);
    g.addEdge(5, 2);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);

    cout << "Topological Sort using Kahn's Algorithm:\n";
    g.topologicalSort();

    return 0;
}