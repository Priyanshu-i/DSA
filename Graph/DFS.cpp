#include <bits/stdc++.h>
using namespace std;
#define MAX_N 105

struct Node{
    vector<int> adj;
};
Node graph[MAX_N];
bool vis[MAX_N];

//T.C = O(V + E)
//S.C = O(V)

inline void DFS(int start){
    stack<int> st;
    st.push(start);
    while(!st.empty()){
        int xt = st.top();
        st.pop();
        vis[xt] = true;
        printf("Traversing Node ID %d\n", xt);
        for(int i = 0; i<graph[xt].adj.size(); i++){
            if(!vis[graph[xt].adj[i]]){
                st.push(graph[xt].adj[i]);
                vis[graph[xt].adj[i]] = true;
            }
        }
    }
}

int main() {
    graph[0].adj.push_back(1);
    graph[0].adj.push_back(2);
    graph[2].adj.push_back(3);
    graph[3].adj.push_back(4);
    DFS(0);
    return 0;
}