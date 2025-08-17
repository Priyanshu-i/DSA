#include <bits/stdc++.h>
using namespace std;
#define MAX_N 105

// T.C = O(V + E)
// S.C = O(V + E)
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

    // DFS
    void topoSortUtil(int v, vector<bool> & visited, stack<int> &St){
        visited[v] = true;
        for(int neighbor : adj[v]){
            if(!visited[neighbor]){
                topoSortUtil(neighbor, visited, St);
            }
        }
        St.push(v);
    }

    void topologicalSort(){
        vector<bool> visited(V, false);
        stack<int> St;
        for(int i = 0; i<V; i++){
            if(!visited[i]){
                topoSortUtil(i, visited, St);
            }
        }
        while(!St.empty()){
            cout<<St.top()<<" ";
            St.pop();
        }
        cout<<endl;
    }
};

int main(){
    Graph g(6);
    g.addEdge(5, 2);
    g.addEdge(5, 0);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);

    cout<<"Topological Sort of the given Graph : \n";
    g.topologicalSort();
    return 0;
}