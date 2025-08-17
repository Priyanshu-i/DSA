#include <bits/stdc++.h>
using namespace std;
#define MAX_N 105

// T.C = O(V + E)
// S.C = O(V + E)

class Graph{
private:
    int V;
    vector<vector<int>> adj;
    vector<bool> visited;

    bool dfsCycle(int start){
        stack<int> dfsStack;
        stack<int> parentStack;

        dfsStack.push(start);
        parentStack.push(-1);
        visited[start] = true;

        while(!dfsStack.empty()){
            int node = dfsStack.top(); dfsStack.pop();
            int parent = parentStack.top(); parentStack.pop();

            for(int neighbor : adj[node]){
                if(!visited[neighbor]){
                    visited[neighbor] = true;
                    dfsStack.push(neighbor);
                    parentStack.push(node);
                }else if(neighbor != parent){
                    // Found a back edge in undirected graph
                    return true;
                }
            }
        }
        return false;
    }
    
public:
        Graph(int V) : V(V), adj(V), visited(V, false) {}
    
        void addEdge(int u, int v){
            adj[u].push_back(v);
            adj[v].push_back(u);    // Undirected
        }
    
        bool hasCycle(){
            for (int i = 0; i<V; i++){
                if(!visited[i]){
                    if(dfsCycle(i)) return true;
                }
            }
            return false;
        }
};

int main(){
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(3, 5);
    g.addEdge(2, 5);

    cout << (g.hasCycle() ? "1\n" : "0\n");

    return 0;
}