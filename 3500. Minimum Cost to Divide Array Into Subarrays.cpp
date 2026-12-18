class Solution {
public:
    vector<long long> prefix1,prefix2;
    vector<long long> dp;

    long long solve(int i,int n,vector<int>&nums,int k){
        if (i == n) return 0;

        if (dp[i] != -1) return dp[i];

        long long ans = 1e18;

        for(int j = i;j<n;j++){
            long long left = prefix1[j+1];
            long long right = prefix2[j+1] - prefix2[i]; 

            // long long sum = (left  + k * count) * right;

            long long sum = (left * right) + (k * (prefix2[n] - prefix2[i]));

            ans = min(ans,sum + solve(j+1,n,nums,k));
        }

        return dp[i] = ans;
    }
    
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        prefix1.resize(n + 1);
        prefix2.resize(n + 1);

        for(int i=0;i<n;i++){
            prefix1[i + 1] = prefix1[i] + nums[i];
            prefix2[i + 1] = prefix2[i] + cost[i];
        }

        dp = vector<long long>(n+1,-1);

        return solve(0,n,nums,k);
    }
};

/*
(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r]).

(prefix[r + 1] + k * i) * (cost[r + 1] - cost[l])
(prefix[r+1] * (cost[r + 1] - cost[l]) + (k * i * (cost[r + 1] - cost[l]))
(prefix[r+1] * (cost[r + 1] - cost[l]) + (k * (cost[r + 1])))

just use Dp over i where curr_sum = (prefix[r+1] * (cost[r + 1] - cost[l]) + (k * (cost[r + 1])))


*/