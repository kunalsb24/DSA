
#include<bits/stdc++.h>
using namespace std;

void DFS(vector<pair<int,int>> adj[], int u,
         stack<int> &st, bool visited[])
{
    visited[u] = true;

    for(auto it : adj[u])
    {
        int v = it.first;

        if(visited[v] == false)
            DFS(adj, v, st, visited);
    }

    st.push(u);
}

void shortestPath(vector<pair<int,int>> adj[], int V, int src)
{
    bool visited[V];

    for(int i = 0; i < V; i++)
        visited[i] = false;

    stack<int> st;

    // Step 1: Topological Sort
    for(int i = 0; i < V; i++)
    {
        if(visited[i] == false)
            DFS(adj, i, st, visited);
    }

    // Step 2: Initialize distances
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;

    // Step 3: Process nodes in topological order
    while(st.empty() == false)
    {
        int u = st.top();
        st.pop();

        if(dist[u] != INT_MAX)
        {
            for(auto it : adj[u])
            {
                int v = it.first;
                int wt = it.second;

                if(dist[u] + wt < dist[v])
                {
                    dist[v] = dist[u] + wt;
                }
            }
        }
    }

    // Step 4: Print shortest distances
    for(int i = 0; i < V; i++)
    {
        if(dist[i] == INT_MAX)
            cout << -1 << " ";
        else
            cout << dist[i] << " ";
    }
}

void addEdge(vector<pair<int,int>> adj[], int u, int v, int wt)
{
    adj[u].push_back({v, wt});
}

int main()
{
    int V = 6;

    vector<pair<int,int>> adj[V];

    addEdge(adj, 0, 1, 2);
    addEdge(adj, 0, 2, 1);
    addEdge(adj, 1, 3, 3);
    addEdge(adj, 1, 4, 2);
    addEdge(adj, 2, 4, 2);
    addEdge(adj, 3, 5, 1);
    addEdge(adj, 4, 5, 4);

    int src = 0;

    shortestPath(adj, V, src);

    return 0;
}
