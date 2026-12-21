class Solution {
public:
    vector<vector<unordered_map<int,bool>>> dp;

    int solve(int i,int j,int diff,int n,int m,string&s1,string&s2){
        if (i == n && j == m){
            return diff == 0;
        }

        if (dp[i][j].count(diff)){
            return dp[i][j][diff];
        }

        int num = 0;

        // digit sequence of s1

        for(int k = i ; k < min(n,i+3);k++){
            if (!isdigit(s1[k])){
                break;
            }

            num = num*10 + (s1[k] - '0');

            if (solve(k+1,j,diff + num,n,m,s1,s2)){
                return dp[i][j][diff]= true;
            }
        }

        num = 0;

        // digit sequence of s2

        for(int k = j ; k < min(m,j+3);k++){
            if (!isdigit(s2[k])){
                break;
            }

            num = num*10 + (s2[k] - '0');

            if (solve(i,k+1,diff - num,n,m,s1,s2)){
                return dp[i][j][diff] = true;
            }
        }

        // if same characters

        if (diff == 0 && i < n && j < m && isalpha(s1[i]) && isalpha(s2[j]) && s1[i] == s2[j]){
            if (solve(i+1,j+1,0,n,m,s1,s2)){
                return dp[i][j][diff] = true;
            }
        }

        // remaining wildcards of s2

        if (diff > 0 && j < m && isalpha(s2[j])){
            if (solve(i,j+1,diff-1,n,m,s1,s2)){
                return dp[i][j][diff] = true;
            }
        }

        // Remaining wildcsrds of s1

        if (diff < 0 && i < n && isalpha(s1[i])){
            if (solve(i+1,j,diff+1,n,m,s1,s2)){
                return dp[i][j][diff] = true;
            }
        }

        return dp[i][j][diff] = false;
    }
    bool possiblyEquals(string s1, string s2) {
        int n = s1.length();
        int m = s2.length();

        dp.resize(n+1,vector<unordered_map<int,bool>>(m+1));


        return solve(0,0,0,n,m,s1,s2);
    }
};

