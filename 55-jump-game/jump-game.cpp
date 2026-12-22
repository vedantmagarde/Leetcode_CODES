class Solution {
public:
    bool f(vector<int>& nums, int i, vector<int>& dp) {

        if (i >= nums.size())
            return false;

        if (i == nums.size() - 1) {
            return true;
        }

        if (dp[i] != -1)
            return dp[i] == 1 ? true : false;

        int ans = false;
        for (int count = 1; count <= nums[i]; count++) {
            if (count + i < nums.size())
                ans = ans || f(nums, count + i,dp);

            if (ans)
                return true;
        }
        return dp[i]=ans;
    }

    bool canJump(vector<int>& nums) {
        vector<int> dp(nums.size() + 1, -1);
        return f(nums, 0, dp);
    }
};