#include<bits/stdc++.h>
using namespace std;

class DisjointSet
{
    vector<int> parent, rank;

public: 

    DisjointSet(int n){
        parent.resize(n);
        rank.resize(n, 0);

        for(int i=0; i<n; i++)
            parent[i]=i;
    }

    int findParent(int node){
        if(parent[node]==node)
            return node;
        
        return parent[node] = findParent(parent[node]);
    }

    void unionByRank(int u, int v){
        int pu = findParent(u);
        int pv = findParent(v);

        if(pu == pv)
            return;
        
        if(rank[pu] < rank[pv])
            parent[pu] = pv;
        
        else if(rank[pv] < rank[pu])
            parent[pv] = pu;

        else{
            parent[pv] = pu;
            rank[pu]++;
        }
    }
};

int main()
{
    int V = 5;

    // {weight, u, v}
    vector<vector<int>> edges = {
        {2, 0, 1},
        {6, 0, 3},
        {3, 1, 2},
        {8, 1, 3},
        {5, 1, 4},
        {7, 2, 4},
        {9, 3, 4}
    };

    // Step 1: Sort edges by weight
    sort(edges.begin(), edges.end());
   
    DisjointSet ds(V);

    int sum = 0;
    int count = 0;

    // Step 2: Process edges
    for(auto it : edges)
    {
        int wt = it[0];
        int u = it[1];
        int v = it[2];

        // Check whether adding edge creates cycle
        if(ds.findParent(u) != ds.findParent(v))
        {
            sum += wt;
            count++;

            ds.unionByRank(u, v);

            cout << u << " - " << v
                 << " : " << wt << endl;
        }

        // MST contains V-1 edges
        if(count == V - 1)
            break;
    }

    if(count != V - 1)
        cout << "Graph is disconnected\n";
    else
        cout << "MST Weight = " << sum << endl;

    return 0;
}
