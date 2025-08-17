#include <bits/stdc++.h>
using namespace std;
#define MAX_N 105
const int INF = 1e9;

// T.C = O((V + E)logV)
// S.C = O(V + E)

vector<pair<int,int>> adj[MAX_N]; //adj[u] = {v, weight}
int dist[MAX_N];    // Shortest distance from src
bool visited[MAX_N];     // processed nodes

void Dijkstra(int source, int n){
    fill(dist, dist + MAX_N, INF);
    fill(visited, visited + MAX_N, false);
    dist[source] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq; //{distance, node}
    pq.push({0, source});

    while(!pq.empty()){
        int d = pq.top().first;     //distance
        int u = pq.top().second;    //node
        pq.pop();

        if(visited[u]) continue;
        visited[u] = true;

        for (auto it : adj[u]) {
            int v = it.first;
            int w = it.second;
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
}


int main() {
    int n = 5; // number of nodes
    adj[0].push_back({1, 10});
    adj[0].push_back({2, 3});
    adj[2].push_back({1, 1});
    adj[1].push_back({3, 2});
    adj[2].push_back({3, 8});
    adj[3].push_back({4, 7});

    Dijkstra(0, n);

    for (int i = 0; i < n; ++i) {
        cout << "Shortest distance to node " << i << " = " << dist[i] << "\n";
    }

    return 0;
}