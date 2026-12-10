class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        
        unordered_map<char,unordered_set<char>> mpp;
        

        for(int i=0;i<mappings.size();i++){
            auto u = mappings[i][0];
            auto v = mappings[i][1];

            mpp[u].insert(v);
            
        }

        int n = s.length();
        int m = sub.length();

        for(int i=0;i<=n-m;i++){
            bool flag = true;

            for(int j=0;j<m;j++){
                char c1 = s[i+j];
                char c2 = sub[j];

                if (c1 == c2) continue;

                if (c1 != c2 && mpp[c2].find(c1) == mpp[c2].end()){
                    flag = false;
                    break;
                }
            }

            if (flag){
                return true;
            }
        }

        return false;

       


    }
};