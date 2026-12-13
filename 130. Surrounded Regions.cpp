class Solution {
public:
    vector<vector<int>> directions = {{-1,0},{0,-1},{1,0},{0,1}};
    void dfs(int i,int j,int n,int m,vector<vector<int>>&vis,vector<vector<char>>&grid){
        if(i<0 || j<0 || i>=n || j>=m || vis[i][j] || grid[i][j] == 'X') return;

        vis[i][j] = 1;

        for(auto &d : directions){
            int ni = i + d[0];
            int nj = j + d[1];

            if (ni>=0 && nj>=0 && ni<n && nj<m && !vis[ni][nj] && grid[ni][nj] == 'O'){
                dfs(ni,nj,n,m,vis,grid);
            }
        }
    }
    void solve(vector<vector<char>>& board) {
        int n = board.size();
        int m = board[0].size();

        vector<vector<int>> vis(n,vector<int>(m,0));

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (i == 0 || i==n-1){
                    if (board[i][j] == 'O' && !vis[i][j]){
                        dfs(i,j,n,m,vis,board);
                    }
                }
                else if (j==0 || j==m-1){
                    if (board[i][j] == 'O' && !vis[i][j]){
                        dfs(i,j,n,m,vis,board);
                    }
                }
            }
        }

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if (board[i][j] == 'O' && !vis[i][j]){
                    board[i][j] = 'X';
                }
            }
        }
    }
};

/*
First we visit all the 'O's which are at boundary and do DFS from them to mark all the 'O's which are connected to them as visited.
then we mark all 'O's which are not visited as 'X'
*/