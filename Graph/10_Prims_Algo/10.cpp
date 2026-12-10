
#include<bits/stdc++.h>
using namespace std;

int prims(int V, vector<pair<int,int>> adj[])
{
    // {weight, node}
    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    vector<bool> visited(V, false);

    int sum = 0;

    // Start from node 0
    pq.push({0, 0});

    while(!pq.empty())
    {
        int wt = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Already included in MST
        if(visited[u])
            continue;

        visited[u] = true;

        // Add edge weight to MST
        sum += wt;

        // Visit adjacent vertices
        for(auto it : adj[u])
        {
            int v = it.first;
            int edgeWt = it.second;

            if(!visited[v])
            {
                pq.push({edgeWt, v});
            }
        }
    }

    return sum;
}

void addEdge(vector<pair<int,int>> adj[], int u, int v, int wt)
{
    adj[u].push_back({v, wt});
    adj[v].push_back({u, wt});
}

int main()
{
    int V = 5;

    vector<pair<int,int>> adj[V];

    addEdge(adj, 0, 1, 2);
    addEdge(adj, 0, 3, 6);
    addEdge(adj, 1, 2, 3);
    addEdge(adj, 1, 3, 8);
    addEdge(adj, 1, 4, 5);
    addEdge(adj, 2, 4, 7);
    addEdge(adj, 3, 4, 9);

    cout << "Minimum Spanning Tree Weight: ";
    cout << prims(V, adj);

    return 0;
}
