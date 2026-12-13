class Solution {
public:
    bool isHappy(int n) {
        auto next = [](int x) {
            int s = 0;
            while (x) { s += (x % 10) * (x % 10); x /= 10; }
            return s;
        };
        int slow = n, fast = next(n);
        while (fast != 1 && slow != fast) {
            slow = next(slow);
            fast = next(next(fast));
        }
        return fast == 1;
    }
};