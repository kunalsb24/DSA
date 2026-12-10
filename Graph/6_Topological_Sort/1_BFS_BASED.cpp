#include<bits/stdc++.h> 
using namespace std; 

void topologicalSort(vector<int> adj[], int V) 
{ 
   vector<int> inDegree(V, 0);

    // Calculate indegree
    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            inDegree[v]++;
        }
    }

    queue<int> q;

    // Add nodes with indegree 0
    for (int i = 0; i < V; i++) {
        if (inDegree[i] == 0)
            q.push(i);
    }

    vector<int> result;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        result.push_back(u);

        for (int v : adj[u]) {
            inDegree[v]--;

            if (inDegree[v] == 0)
                q.push(v);
        }
    }

    // Cycle detection
    if (result.size() != V) {
        cout << "Cycle exists";
        return;
    }

    // Topological ordering
    for (int x : result)
        cout << x << " ";
}

void addEdge(vector<int> adj[], int u, int v){
    adj[u].push_back(v);
}

int main() 
{ 
	int V=5;
	vector<int> adj[V];
	addEdge(adj,0, 2); 
    addEdge(adj,0, 3); 
    addEdge(adj,1, 3); 
    addEdge(adj,1, 4); 
    addEdge(adj,2, 3);  
  
    cout << "Following is a Topological Sort of\n"; 
    topologicalSort(adj,V);

	return 0; 
} 
