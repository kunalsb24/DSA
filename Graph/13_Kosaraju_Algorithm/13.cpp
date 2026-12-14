
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    // First DFS: Store vertices according to finishing time
    void dfs(int node, vector<int> adj[],
             vector<int>& vis, stack<int>& st) {

        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs(it, adj, vis, st);
            }
        }

        st.push(node);
    }

    // Second DFS: Collect vertices of each SCC
    void dfs2(int node, vector<vector<int>>& transpose,
            vector<int>& vis, vector<int>& component) {

        vis[node] = 1;

        component.push_back(node);

        for (auto it : transpose[node]) {
            if (!vis[it]) {
                dfs2(it, transpose, vis, component);
            }
        }
    }
public:

    void kosaraju(int V, vector<int> adj[]) {

        vector<int> vis(V, 0);
        stack<int> st;

        // Step 1: Perform DFS and fill the stack
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                dfs(i, adj, vis, st);
            }
        }

        // Step 2: Reverse all edges (Transpose graph)
        vector<vector<int>> transpose(V);

        for (int i = 0; i < V; i++) {
            vis[i] = 0;

            for (auto it : adj[i]) {
                transpose[it].push_back(i);
            }
        }

        // Step 3: Perform DFS on transpose graph
        int count = 0;

        cout << "\nStrongly Connected Components:\n";

        while (!st.empty()) {

            int node = st.top();
            st.pop();

            if (!vis[node]) {

                count++;

                vector<int> component;

                dfs2(node, transpose, vis, component);

                cout << "SCC " << count << ": ";

                for (auto it : component) {
                    cout << it << " ";
                }

                cout << endl;
            }
        }

        cout << "\nTotal SCCs = " << count << endl;
    }
};

int main() {

    int V = 7;

    vector<int> adj[V];

    // Directed edges
    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(0);

    adj[2].push_back(3);

    adj[3].push_back(4);
    adj[4].push_back(3);

    adj[4].push_back(5);

    adj[5].push_back(6);
    adj[6].push_back(5);

    Solution obj;

    obj.kosaraju(V, adj);

    return 0;
}
