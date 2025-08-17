#include <bits/stdc++.h>
using namespace std;

// Sorting Edges : O(E.logE)
// DSU operation : O(E.alpha(V))
// T.C = O(E.logE + V.alpha(V))
// S.C = O(V + E)

class Edge{
public:
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
};

class DisjointSet{
private:    
    vector<int> parent, size;

public: 
    DisjointSet(int n) : parent(n), size(n, 1) {
        for(int i = 0; i<n; i++)
            parent[i] = i;
    }
    int find(int x){
        if(parent[x] != x)
            parent[x] = find(parent[x]);    // Path Compression
        return parent[x];
    }
    bool unite(int x, int y){
        int xr = find(x), yr = find(y);
        if(xr == yr) return false;
        // Union by size
        if(size[xr] < size[yr]){
            parent[xr] = yr;
            size[yr] += size[xr];
        }else{
            parent[yr] = xr;
            size[xr] += size[yr];
        }
        return true;
    }
};

class Graph{
private:
    int V;
    vector<Edge> edges;

public:
    Graph(int v) : V(v) {}

    void addEdge(int u, int v, int weight){
        edges.emplace_back(u, v, weight);
    }

    static bool compareEdges(const Edge &a, const Edge &b){
        return a.weight < b.weight;
    }

    pair<int, vector<tuple<int,int,int>>> kruskalMST(){
        sort(edges.begin(), edges.end(), compareEdges);

        DisjointSet dsu(V);
        vector<tuple<int,int,int>> mstEdges;
        int mstWeight = 0;

        for(const Edge & e : edges){
            if(dsu.unite(e.u, e.v)){
                mstWeight += e.weight;
                // Optional : store edges;
                mstEdges.emplace_back(e.u, e.v, e.weight);
            }
        }
        return {mstWeight, mstEdges};
    }
};

int main(){
    Graph g(5);
    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 8);
    g.addEdge(1, 4, 5);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    auto it = g.kruskalMST();
    auto totalWeight = it.first;
    auto mstEdges = it.second;
    cout << "Total weight of MST: " << totalWeight << "\n";
    // cout << "Edges in MST:\n";
    cout<<"\nEdges\tWeight\n";
    for (auto it : mstEdges) {
        auto u = get<0>(it);
        auto v = get<1>(it);
        auto w = get<2>(it);
        cout << u << " - " << v << " : " << w << "\n";
    }

    return 0;
}