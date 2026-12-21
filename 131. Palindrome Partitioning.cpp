class Solution {
public:
    vector<vector<string>> ans;
    int dp[17][17];
    bool is_palindrome(string&s,int i,int j){
       if (i >= j){
           return true;
       }
       if (dp[i][j] != -1){
           return dp[i][j];
       }

        if (s[i] != s[j]){
            return dp[i][j] = false;
        }

        return dp[i][j] = is_palindrome(s,i+1,j-1);
    }
    void solve(int i,int n,string&s,vector<string>&temp){
        if (i == n){
            ans.push_back(temp);
            return;
        }

        for(int j = i;j<n;j++){
            if (is_palindrome(s,i,j)){
                temp.push_back(s.substr(i,j-i+1));

                solve(j+1,n,s,temp);

                temp.pop_back();
            }
        }
    }
    vector<vector<string>> partition(string s) {
        

        int n = s.length();
        vector<string> temp;

        memset(dp,-1,sizeof(dp));

        solve(0,n,s,temp);

        return ans;
    }
};

/*
    given n = 16
    so we can do backtracking  for all valid partitions and check if s[i..j] is palindrome or not by dp[i][j]
   
*/