class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Step 1: Calculate left array
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Step 2: Calculate right array
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Step 3: Try replacing every element
        for (int i = 0; i < n; i++) {

            // Extend left subarray
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            // Extend right subarray
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }

            // Connect both subarrays
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, left[i - 1] + 1
                               + right[i + 1]);
            }
        }

        return ans;
    }
};