class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int pivot = n - 2;

        // 1. Find the rightmost index where nums[pivot] < nums[pivot + 1]
        while (pivot >= 0 && nums[pivot] >= nums[pivot + 1]) {
            --pivot;
        }

        // 2. If a valid pivot exists, swap it with the rightmost element > nums[pivot]
        if (pivot >= 0) {
            int j = n - 1;
            while (nums[j] <= nums[pivot]) {
                --j;
            }
            swap(nums[pivot], nums[j]);
        }

        // 3. Reverse the suffix after pivot (or the whole array if pivot == -1)
        reverse(nums.begin() + pivot + 1, nums.end());
    }
};