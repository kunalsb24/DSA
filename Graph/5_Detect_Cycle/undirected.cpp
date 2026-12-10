#include<bits/stdc++.h> 
using namespace std; 

bool dfs(int s, int parent, vector<int> adj[], vector<int>& visited) {
    
    visited[s] = true;

    for (int u : adj[s]) {
        
        if (!visited[u]) {
            if (dfs(u, s, adj, visited))
                return true;
        }
        else if (u != parent) {
            return true;
        }
    }
    
    return false;
}

bool hasCycle(int V, vector<int> adj[]) {
    vector<int> visited(V, 0);

    // Handle disconnected components
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            if (dfs(i, -1, adj, visited))
                return true;
        }
    }

    return false;
}

void addEdge(vector<int> adj[], int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

int main() 
{ 
	int V=6;
	vector<int> adj[V];
	addEdge(adj,0,1); 
	addEdge(adj,1,2); 
	addEdge(adj,2,4); 
	addEdge(adj,4,5); 
	addEdge(adj,1,3);
	addEdge(adj,2,3);

	if(hasCycle(V, adj))
	    cout<<"Cycle found";
	else
	    cout<<"No cycle found";

	return 0; 
} 
