#include <bits/stdc++.h>
using namespace std;

//T.C = O(V + E);
//S.C = O(V + E);

class Graph{
private:
    int V;
    vector<vector<int>> adj;
    vector<bool> visited;

    void dfs(int start){
        stack<int> dfsSt;
        dfsSt.push(start);
        visited[start] = true;
        while(!dfsSt.empty()){
            int node = dfsSt.top();
            dfsSt.pop();

            for(int neighbor : adj[node]){
                if(!visited[neighbor]){
                    dfsSt.push(neighbor);
                    visited[neighbor] = true;
                }
            }
        }
    }
public: 
    Graph(int v) : V(v), adj(v), visited(v, false) {}

    void addEdge(int u, int v){
        adj[u].push_back(v);
        adj[v].push_back(u);    // undirected graph
    }

    int cntConnectedComp(){
        // apply dfs on all nodes, which left-> cnt track;
        int comp = 0;
        for(int i = 0; i<V; i++){
            if(!visited[i]){
                dfs(i);
                comp++;
            }
        }
        return comp;
    }
};
int main(){
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(3, 5);
    // Node 4 is isolated

    cout << g.cntConnectedComp() << endl;  // Output: 3
    return 0;
}