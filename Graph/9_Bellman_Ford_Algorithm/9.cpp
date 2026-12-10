
#include<bits/stdc++.h>
using namespace std;

void bellmanFord(int V, vector<vector<int>>& edges, int src)
{
    vector<long long> dist(V, LLONG_MAX);

    dist[src] = 0;

    // Step 1: Relax all edges V-1 times
    for(int i = 0; i < V - 1; i++)
    {
        bool updated = false;

        for(auto it : edges)
        {
            int u = it[0];
            int v = it[1];
            int wt = it[2];

            if(dist[u] != LLONG_MAX &&
               dist[u] + wt < dist[v])
            {
                dist[v] = dist[u] + wt;
                updated = true;
            }
        }

        // Optimization: Stop if no update occurs
        if(!updated)
            break;
    }

    // Step 2: Check for negative weight cycle
    for(auto it : edges)
    {
        int u = it[0];
        int v = it[1];
        int wt = it[2];

        if(dist[u] != LLONG_MAX &&
           dist[u] + wt < dist[v])
        {
            cout << "Negative weight cycle detected";
            return;
        }
    }

    // Step 3: Print shortest distances
    for(int i = 0; i < V; i++)
    {
        if(dist[i] == LLONG_MAX)
            cout << -1 << " ";
        else
            cout << dist[i] << " ";
    }
}

int main()
{
    int V = 5;

    vector<vector<int>> edges = {
        {0, 1, 4},
        {0, 2, 5},
        {1, 2, -3},
        {1, 3, 6},
        {2, 3, 2},
        {3, 4, 3}
    };

    int src = 0;

    bellmanFord(V, edges, src);

    return 0;
}
