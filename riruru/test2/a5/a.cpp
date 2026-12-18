#include <bits/stdc++.h>
using namespace std;

int main() {
    // Fast I/O for large inputs
    ios::sync_with_stdio(false);
    cin.tie(NULL);


    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }
    queue<int>q;
    int node2=1;
    vector<int>vis(n+1,0);
    vis[node2]=1;
    q.push(node2);
    while(!q.empty()){
        int node=q.front();
        cout<<node<<" ";
        q.pop();
        // for (auto it:adj[node]){
        //     if(!vis[it]){
        //         q.push(it);
        //         vis[it]=1;
        //     }
        // }
        for (int i=adj[node].size()-1;i>=0;i--){
            if(!vis[adj[node][i]]){
                q.push(adj[node][i]);
                vis[adj[node][i]]=1;
            }

        }
    }

    }
