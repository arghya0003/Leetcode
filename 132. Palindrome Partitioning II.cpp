class Solution {
public:
    int dp1[2001][2001];
    int dp2[2001];
    bool is_palindrome(string&s,int i,int j){
        if (i >= j){
            return true;
        }
        if (dp1[i][j] != -1){
            return dp1[i][j];
        }
        if (s[i] != s[j]){
            return dp1[i][j] = false;
        }

        return dp1[i][j] = is_palindrome(s,i+1,j-1);
    }
    int solve(int i,int n,string&s){
        if (i == n){
            return 0;
        }

       if (dp2[i] != -1){
            return dp2[i];
        }

        int ans = 1e9;

        for(int j = i;j<n;j++){
            if (is_palindrome(s,i,j)){
                ans = min(ans,1 + solve(j+1,n,s));
            }
        }

        return dp2[i] = ans;
    }
    int minCut(string s) {
        int n = s.length();

        memset(dp1,-1,sizeof(dp1));
        memset(dp2,-1,sizeof(dp2));

        return solve(0,n,s) - 1;
    }
};

/*
    use dp1[i][j] to check if s[i..j] is palindrome or not
    use dp2[i] to store the minimum cuts needed for s[i..n-1]

    partition s[i..j] if it is palindrome and then recursively call for s[j+1..n-1]

*/

