class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();

        unordered_map<int,int> mpp;

        for(int i=0;i<n;i++){
            mpp[nums[i]] = i;
        }

        for(int i=0;i<operations.size();i++){
            int o = operations[i][0];
            int n = operations[i][1];

            if (mpp.find(o) != mpp.end()){
                int idx = mpp[o];

                nums[idx] = n;

                mpp[n] = idx;
            }
        }

        return nums;
    }
};