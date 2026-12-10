
#include<bits/stdc++.h>
using namespace std;

vector<int> dijkstra(int V, vector<vector<int>> adj[], int src)
{
    // Min heap: {distance, node}
    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    vector<int> dist(V, INT_MAX);

    // Source distance = 0
    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Skip outdated entries
        if(d > dist[u])
            continue;

        // Visit adjacent nodes
        for(auto it : adj[u])
        {
            int v = it[0];
            int wt = it[1];

            if(dist[u] + wt < dist[v])
            {
                dist[v] = dist[u] + wt;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

void addEdge(vector<vector<int>> adj[], int u, int v, int wt)
{
    adj[u].push_back({v, wt});
    adj[v].push_back({u, wt}); // Undirected graph
}

int main()
{
    int V = 5;

    vector<vector<int>> adj[V];

    addEdge(adj, 0, 1, 2);
    addEdge(adj, 0, 2, 4);
    addEdge(adj, 1, 2, 1);
    addEdge(adj, 1, 3, 7);
    addEdge(adj, 2, 4, 3);
    addEdge(adj, 3, 4, 1);

    int src = 0;

    vector<int> ans = dijkstra(V, adj, src);

    for(int i = 0; i < V; i++)
        cout << ans[i] << " ";

    return 0;
}
