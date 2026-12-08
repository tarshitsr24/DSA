
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0;
        long long leftSum = 0;

        int n = nums.size();
        int ans = 0;
        long long mini = LLONG_MAX;

        // Calculate total sum
        for (int x : nums) {
            totalSum += x;
        }

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];

            long long leftAvg = leftSum / (i + 1);

            long long rightSum = totalSum - leftSum;

            long long rightAvg = 0;

            // Avoid division by zero
            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};
