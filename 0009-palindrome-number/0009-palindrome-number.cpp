
class Solution {
public:
    bool isPalindrome(int x) {
        int ans = 0;
        int og = x;

        if (x < 0) return false;

        while (x != 0) {
            if(ans > INT_MAX/10 || ans < INT_MIN/10){
                return 0;
            }
            int digits = x % 10;
            ans = (ans * 10) + digits;
            x /= 10;
        }

        return ans == og;
    }
};
