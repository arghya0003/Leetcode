class Solution {
public:
    void solve(int i,int j,int n,int m,vector<vector<int>>&vis,vector<vector<int>>&grid){
        if (i<0 || j<0 || i>=n || j>=m || vis[i][j] || grid[i][j] == 0) return;

        vis[i][j] = 1;

        solve(i+1,j,n,m,vis,grid);
        solve(i,j+1,n,m,vis,grid);
        solve(i-1,j,n,m,vis,grid);
        solve(i,j-1,n,m,vis,grid);
    }

    int islands(vector<vector<int>>&grid){
        int n = grid.size();
        int m = grid[0].size();

        int count = 0;
        vector<vector<int>> vis(n,vector<int>(m,0));

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (grid[i][j] == 1 && !vis[i][j]){
                    count++;
                    solve(i,j,n,m,vis,grid);
                }
            }
        }

        return count;
    }

    int minDays(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        int count = 0;
        vector<vector<int>> vis(n,vector<int>(m,0));

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (grid[i][j] == 1 && !vis[i][j]){
                    count++;
                    solve(i,j,n,m,vis,grid);
                }
            }
        }

        if (count != 1) return 0;
        
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (grid[i][j] == 1){
                    grid[i][j] = 0;

                    if (islands(grid) != 1) return 1;

                    grid[i][j] = 1;
                }
            }
        }
        return 2;
    }
};

/*
    first we check no of islands ,if != 1 then return 0
    else we try to remove each cell of 1 and check if no of islands != 1 then return 1
    else return 2 cause i.e. the minimum ways to disconnect the island

*/