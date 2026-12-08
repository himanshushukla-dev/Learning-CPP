class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int num : nums) {
            totalSum += num;
        }
        
        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;
        int ansIndex = 0;
        
        for (int i = 0; i < n; ++i) {
            prefixSum += nums[i];
            long long suffixSum = totalSum - prefixSum;
            
            long long leftAvg = prefixSum / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : suffixSum / (n - i - 1);
            
            long long diff = abs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ansIndex = i;
            }
        }
        
        return ansIndex;
    }
};