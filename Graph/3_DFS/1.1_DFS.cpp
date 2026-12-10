#include <bits/stdc++.h>
using namespace std;

void DFSRec(vector<vector<int> >& adj, int s, vector<bool>& visited)
{
    visited[s] = true;
    cout << s << " ";

    for (int u : adj[s]) {
        if (!visited[u]) {
            DFSRec(adj, u, visited);
        }
    }
}

void DFS(vector<vector<int> > &adj, int V, int s)
{
    vector<bool> visited(V, false);
    DFSRec(adj, s, visited);
}

void addEdge(vector<vector<int> >& adj, int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}

int main()
{
    int V = 5;

    vector<vector<int> > adj(V);

    addEdge(adj, 0, 1);
    addEdge(adj, 0, 2);
    addEdge(adj, 2, 3);
    addEdge(adj, 1, 3);
    addEdge(adj, 1, 4);
    addEdge(adj, 3, 4);

    cout << "Following is Depth First Traversal:\n";
    DFS(adj, V, 0);

    return 0;
}