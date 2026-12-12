class Solution {
public:
    int mySqrt(int x) {
        if (x < 2) return x;

        long left = 1;
        long right = x / 2;
        int ans = 1;

        while (left <= right) {
            long mid = left + (right - left) / 2;
            long square = mid * mid;

            if (square == x) {
                return mid;
            } else if (square < x) {
                ans = mid;       // mid is a valid floor candidate
                left = mid + 1;  // try to find a larger one
            } else {
                right = mid - 1; // mid is too big
            }
        }

        return ans;
    }
};