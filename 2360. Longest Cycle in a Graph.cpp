class Solution {
public:
    int longestCycle(vector<int>& edges) {
        int n = edges.size();

        
        vector<int> indegree(n,0);

        vector<vector<int>> adj(n);
        
        for (int i = 0; i < n; i++) {
            if (edges[i] != -1) {
                adj[i].push_back(edges[i]);
                indegree[edges[i]]++;
            }
        }

        queue<int> q;
        for(int i=0;i<n;i++){
            if (indegree[i] == 0){
                q.push(i);
            }
        }

        int count = 0;

        while(!q.empty()){
            auto node = q.front();
            q.pop();
            
            count++;
            
            for(auto it : adj[node]){
                indegree[it]--;
                
                if (indegree[it] == 0){
                    q.push(it);
                }
            }
        }
        
        if (count == n){
            return -1;
        }

        int ans = -1e9;

        vector<int> vis(n,0);

        for(int i= 0 ;i<n;i++){
            if (indegree[i] > 0 && !vis[i]){
                int count = 0;
                int node = i;

                while(!vis[node]){
                    count++;
                    vis[node] = 1;

                    node = adj[node][0];
                }

                ans = max(ans,count);
            }
        }
        
        return ans;
    }
};

/*
first we do Topo sort to remove the nodes not in any cycle
then do DFS to the nodes with indegree > 0 to get the cycle
take max of all cycle length

*/