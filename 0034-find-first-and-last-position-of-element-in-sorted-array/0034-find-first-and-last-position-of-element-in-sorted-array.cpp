class Solution {
private:
    int findBound(const vector<int>& nums, int target, bool findFirst) {
        int left = 0;
        int right = static_cast<int>(nums.size()) - 1;
        int bound = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target) {
                bound = mid;
                if (findFirst) {
                    right = mid - 1; // Keep searching left for an earlier occurrence
                } else {
                    left = mid + 1;  // Keep searching right for a later occurrence
                }
            } else if (nums[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return bound;
    }

public:
    vector<int> searchRange(vector<int>& nums, int target) {
        if (nums.empty()) {
            return {-1, -1};
        }

        int first = findBound(nums, target, true);
        if (first == -1) {
            return {-1, -1};
        }

        int last = findBound(nums, target, false);
        return {first, last};
    }
};