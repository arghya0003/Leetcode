class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = graph.size();

        using T = tuple<int,int,int>; // {dis,node,mask}

        priority_queue<T,vector<T>,greater<T>>pq;

        vector<vector<int>> dis(n,vector<int>(1<<n,INT_MAX));

        for(int i=0;i<n;i++){
            int mask = 1 << i;

            pq.push({0,i,mask});
            dis[i][mask] = 0;
        }

        while(!pq.empty()){
            auto [d,node,mask] = pq.top();
            pq.pop();

            if (mask == (1<<n) - 1){
                return d;
            }

            if (d > dis[node][mask]){
                continue;
            }

            for(auto &it : graph[node]){
                int new_mask = mask | (1<<it);

                if (dis[it][new_mask] > 1 + dis[node][mask]){
                    dis[it][new_mask] = 1 + dis[node][mask];

                    pq.push({dis[it][new_mask],it,new_mask});
                }
            }
        }

       return -1;


    }
};

/*
use Dijkstra Algo where state is {dis,node,mask} where mask is the bitmask of visited nodes
when mask == (1<<n) - 1 => all nodes are visited then return the distance
*/