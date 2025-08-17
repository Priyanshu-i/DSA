#include <bits/stdc++.h>
using namespace std;

// T.C = O(V.E)
// S.C = O(V + E)

const int INF = 1e9;

class Edge{
public:
    int src, dest, weight;
    Edge(int s, int d, int w) : src(s), dest(d), weight(w) {}
};

class Graph{
public:
    int V;
    vector<Edge> edges;
    Graph(int v) : V(v) {}

    void addEdge(int u, int v, int w){
        edges.emplace_back(u, v, w);
    }
};

class BellmanFord{
private:    
    vector<int> distance;
    vector<int> predecessor;

public:
    BellmanFord(const Graph& graph, int source){
        int V = graph.V;
        distance.resize(V, INF);
        predecessor.resize(V, -1);
        distance[source] = 0;

        // Relax edges V-1 times
        for(int i = 1; i<V; ++i){
            for(const Edge& e : graph.edges){
                if(distance[e.src] != INF && distance[e.src] + e.weight < distance[e.dest]){
                    distance[e.dest] = distance[e.src] + e.weight;
                    predecessor[e.dest] = e.src;
                }
            }
        }
        // Check for negative-weight cycles // After relaxing all if still condition true -> -ve cycles.
        for (const Edge& e : graph.edges){
            if(distance[e.src] != INF && distance[e.src] + e.weight < distance[e.dest]){
                throw runtime_error("Graph contains a negative weight cycle");
            }
        }
    }
    void printDistances(int source) const{
        cout << "Vertex\tDistance from Source " << source << "\n";
        for (int i = 0; i < distance.size(); ++i) {
            cout << i << "\t" << (distance[i] == INF ? "INF" : to_string(distance[i])) << "\n";
        }
    }

    void printPath(int v){
        if(predecessor[v] == -1){
            cout<<v;
            return;
        }
        printPath(predecessor[v]);
        cout<<" -> "<<v;
    }
};

int main() {
    Graph g(5);
    g.addEdge(0, 1, -1);
    g.addEdge(0, 2, 4);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 2);
    g.addEdge(1, 4, 2);
    g.addEdge(3, 2, 5);
    g.addEdge(3, 1, 1);
    g.addEdge(4, 3, -3);

    try {
        BellmanFord bf(g, 0);
        bf.printDistances(0);
        cout<<"\n";
        for(int i = 0; i<5; i++){
            cout<<"\nDistance of 0 to "<<i<<" : ";
            bf.printPath(i);
        }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }


    return 0;
}
