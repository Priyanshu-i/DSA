#include <bits/stdc++.h>
using namespace std;

// T.C = O(V + E);
// S.C = O(V + E);

class Graph{
private:
    int V;
    vector<vector<int>> adj;

public:
    Graph(int v) : V(v), adj(v) {}

    void addEdge(int u, int v){
        adj[u].push_back(v);
    }

    Graph getTranspose() const{
        Graph transposed(V);
        for(int u = 0; u < V; u++){
            for(int v : adj[u]){
                transposed.addEdge(v, u);
            }
        }
        return transposed;
    }

    void DFSUtil(int u, vector<bool>& visited, vector<int> &component) const{
        visited[u] = true;
        component.push_back(u);
        for(int v : adj[u]){
            if(!visited[v]){
                DFSUtil(v, visited, component);
            }
        }
    }

    void fillOrder(int u, vector<bool> &visited, stack<int> &Stack) const{
        // a type of Dfs also, Stack because we need finish time in reverse order.
        visited[u] = true;
        for(int v : adj[u]){
            if(!visited[v]){
                fillOrder(v, visited, Stack);
            }
        }
        Stack.push(u);
    }

    vector<vector<int>> findSCCs() const{
        stack<int> Stack;
        vector<bool> visited(V, false);

        // Step 1: Fill vertices in stack according to finishing times
        for (int i = 0; i < V; ++i) {
            if(!visited[i]){
                fillOrder(i, visited, Stack);
            }
        }
        // Step 2: Transpose the graph
        Graph transposed = getTranspose();

        // Step 3: DFS on transposed graph in order of stack
        fill(visited.begin(), visited.end(), false);
        vector<vector<int>> SCCs;

        while(!Stack.empty()){
            int u = Stack.top();
            Stack.pop();

            if(!visited[u]){
                vector<int> component;
                transposed.DFSUtil(u, visited, component);
                SCCs.push_back(component);
            }
        }
        return SCCs;
    }
};

int main() {
    Graph g(5);
    g.addEdge(1, 0);
    g.addEdge(0, 2);
    g.addEdge(2, 1);
    g.addEdge(0, 3);
    g.addEdge(3, 4);

    auto SCCs = g.findSCCs();
    cout << "Strongly Connected Components:\n";
    for (const auto& comp : SCCs) {
        for (int node : comp)
            cout << node << " ";
        cout << "\n";
    }
    return 0;
}

/* 
Comparison with Tarjan’s Algorithm
| Feature | Kosaraju | Tarjan | 
| DFS passes | 2 | 1 | 
| Stack usage | Explicit + implicit | Single stack | 
| Transpose needed | ✅ Yes | ❌ No | 
| Time complexity | O(V + E) | O(V + E) | 
| Space complexity | O(V + E) | O(V + E) | 

using const after arguments : we can't change the value of variable inside function,
, --> Constant member function,
It cannot change the values of the object's member variables. 🚫
It can only call other const member functions of the same class.

class MyClass {
private:
    int value;

public:
    void setValue(int v) { // Can modify 'value'
        value = v;
    }

    int getValue() const { // Cannot modify 'value'
        // value = 10;  // This would cause a compile-time error!
        return value;
    }
};

int main() {
    const MyClass obj; // A constant object
    // obj.setValue(5); // Error: cannot call a non-const function on a const object
    obj.getValue();  // OK: can call a const function
    return 0;
}
*/