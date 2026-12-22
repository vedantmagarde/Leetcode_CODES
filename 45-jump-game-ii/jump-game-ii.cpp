class Solution {
public:
    int f(vector<int>& nums, int i, vector<int>& dp) {

        if (i >= nums.size() - 1) {
            return 0;
        }

        if (dp[i] != -1)
            return dp[i];

        int ans = INT_MAX;
        for (int count = 1; count <= nums[i]; count++) {
            ans = min(ans, f(nums, count + i, dp));
        }
        return dp[i] = ans == INT_MAX ? INT_MAX : 1 + ans;
    }
    int jump(vector<int>& nums) {
        vector<int> dp(nums.size() + 1, -1);
        return f(nums, 0, dp);
    }
};