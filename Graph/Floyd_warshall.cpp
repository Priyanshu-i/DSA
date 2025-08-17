#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

//T.C = O(V^3)
//S.C = O(V^2)

class Graph{
private:
    int V;
    vector<vector<int>> dist;

public:
    Graph(int v) : V(v), dist(v, vector<int>(v, INF)){
        for(int i = 0; i<V; i++)
            dist[i][i] = 0; //Distance to self node = 0;
    }
    void addEdge(int u, int v, int weight){
        dist[u][v] = weight;    //For directed
    }
    void floydWarshall(){
        for(int k = 0; k<V; k++){
            for(int i = 0; i<V; i++){
                for(int j = 0; j<V; j++){
                    if(dist[i][k] < INF && dist[k][j] < INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    void printDistanceMatrix() {
        cout << "All-pairs shortest path matrix:\n";
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (dist[i][j] == INF)
                    cout << "INF\t";
                else
                    cout << dist[i][j] << "\t";
            }
            cout << "\n";
        }
    }
    bool hasNegativeCycle() {
        for (int i = 0; i < V; ++i)
            if (dist[i][i] < 0)
                return true;
        return false;
    }
};

int main(){
    Graph g(4);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 3, 10);
    g.addEdge(1, 2, 3);
    g.addEdge(2, 3, 1);

    g.floydWarshall();

    if (g.hasNegativeCycle()) {
        cout << "Graph contains a negative weight cycle.\n";
    } else {
        g.printDistanceMatrix();
    }

    return 0;
}