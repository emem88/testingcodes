#include <bits/stdc++.h>
using namespace std;



    void dfs(vector<int>adj[],int node,vector<int>&vis){
        vis[node]=1;
        cout<<node<<" ";
        // for (auto it:adj[node]){
        //     if(!vis[it]){
        //         dfs(adj,it,vis);
        //     }
        // }
        for (int i=adj[node].size()-1;i>=0;i--){
            if(!vis[adj[node][i]]){
                
                dfs(adj,adj[node][i],vis);
            }

        }

    }



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;

    cin >> n >> m;
    vector<int> u(m), v(m);
    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];

    vector<int>adj[n + 1];
    for (int i = 0; i < m; i++) {
        adj[u[i]].push_back(v[i]);
        adj[v[i]].push_back(u[i]);
    }
    vector<int>vis(n+1,0);
    dfs(adj,1,vis);
    return 0;




}
