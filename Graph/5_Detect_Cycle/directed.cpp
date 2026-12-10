#include<bits/stdc++.h> 
using namespace std; 

bool DFS(int s,
         vector<vector<int> >& adj,
         vector<bool>& visited,
         vector<bool>& inPath)
{
    visited[s] = true;
    inPath[s] = true;

    for (int v : adj[s]) {

        if (!visited[v]) {
            if (DFS(v, adj, visited, inPath))
                return true;
        }
        else if (inPath[v]) {
            return true;
        }
    }

    inPath[s] = false;
    return false;
}

bool hasCycle(int V, vector<vector<int> >& adj)
{
    vector<bool> visited(V, false);
    vector<bool> inPath(V, false);

    for (int i = 0; i < V; i++) {
        // What goes here?
        if (!visited[i]) {
            if (DFS(i, adj, visited, inPath))
                    return true;
        }
    }

    return false;
}

void addEdge(vector<vector<int> >& adj, int u, int v){
    adj[u].push_back(v);
}

int main() 
{ 
	int V=6;
	vector<vector<int> > adj(V);
	addEdge(adj,0,1); 
	addEdge(adj,2,1); 
	addEdge(adj,2,3); 
	addEdge(adj,3,4); 
	addEdge(adj,4,5);
	addEdge(adj,5,3);

	if(hasCycle(V, adj))
	    cout<<"Cycle found";
	else
	    cout<<"No cycle found";

	return 0; 
} 
