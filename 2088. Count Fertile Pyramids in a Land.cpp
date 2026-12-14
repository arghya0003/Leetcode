class Solution {
public:
    int dp1[1001][1001];
    int dp2[1001][1001];
    int dfs1(int i,int j,int n,int m,vector<vector<int>>&grid){
        if(i>=n || j>=m || j<0 || grid[i][j] == 0) return 0;

        if (dp1[i][j] != -1){
            return dp1[i][j];
        }

        int op1 = dfs1(i+1,j+1,n,m,grid);
        int op2 = dfs1(i+1,j,n,m,grid);
        int op3 = dfs1(i+1,j-1,n,m,grid);

        return dp1[i][j] = 1 + min({op1,op2,op3});
    }
    int dfs2(int i,int j,int n,int m,vector<vector<int>>&grid){
         if(j>=m || j<0 || i<0 || grid[i][j] == 0) return 0;

         if(dp2[i][j] != -1){
            return dp2[i][j];
         }

        int op1 = dfs2(i-1,j-1,n,m,grid);
        int op2 = dfs2(i-1,j,n,m,grid);
        int op3 = dfs2(i-1,j+1,n,m,grid);

        return dp2[i][j] = 1 + min({op1,op2,op3});
    }
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        int count1 = 0,count2 = 0;

        memset(dp1,-1,sizeof(dp1));
        memset(dp2,-1,sizeof(dp2));

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (grid[i][j] == 1){
                    count1 += dfs1(i,j,n,m,grid) - 1;
                }
            }
        }

        for(int i=n-1;i>=0;i--){
            for(int j=m-1;j>=0;j--){
                if (grid[i][j] == 1){
                    count2 += dfs2(i,j,n,m,grid) - 1;
                }
            }
        }

        return count1 + count2;
    }
};
/*
We do DFS to find count the total normal pyramids from each cell of 1 and return total_count - 1 as height 1 is not counted
Do the same for inverted pyramids and return the sum of both counts

ALso use dp1 and dp2 to store the results of dfs1 and dfs2 respectively to avoid recomputation of same cell
*/