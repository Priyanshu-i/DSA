#include <bits/stdc++.h>
using namespace std;

// T.C = O(E log V) or O(E log E)
// S.C = O(V + E) or O(E)

class Graph{
private:
    int V;
    vector<vector<pair<int,int>>> adj; // adj[u] = {v, weight}

public:
    Graph(int v) : V(v) , adj(v) {}

    void addEdge(int u, int v, int weight){
        adj[u].emplace_back(v, weight);
        adj[v].emplace_back(u, weight); //undirected
    }
    
    int primMST(){
        // Nothing but traversing all nodes with min weights;
        vector<bool> inMST(V, false);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

        int totalWeight = 0;
        pq.emplace(0,0); // {weight, node}

        while(!pq.empty()){
            auto it = pq.top();
            pq.pop();
            int weight = it.first;
            int u = it.second;

            if(inMST[u]) continue;
            inMST[u] = true;
            totalWeight += weight;

            for(auto it : adj[u]){
                int v = it.first;
                int w = it.second;
                if(!inMST[v]){
                    pq.emplace(w, v);
                }
            }
        }
        return totalWeight;
    }
};
int main() {
    Graph g(5);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 8);
    g.addEdge(1, 4, 5);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    cout << "Total weight of MST: " << g.primMST() << endl;
    // if want edges list, track parent[v] = u

    return 0;
}