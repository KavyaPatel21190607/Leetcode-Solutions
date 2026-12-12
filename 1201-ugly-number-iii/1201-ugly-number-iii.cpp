class Solution {
private:
    long long gcd(long long x, long long y) {
        while (y != 0) {
            long long t = x % y;
            x = y;
            y = t;
        }
        return x;
    }

    long long lcm(long long x, long long y) {
        if (x == 0 || y == 0) return 0;
        return (x / gcd(x, y)) * y;
    }

    long long countUgly(long long k, long long a, long long b, long long c,
                        long long ab, long long bc, long long ac, long long abc) {
        return (k / a) + (k / b) + (k / c)
               - (k / ab) - (k / bc) - (k / ac)
               + (k / abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);

        long long low = 1;
        long long high = 2000000000LL;
        long long ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid, la, lb, lc, ab, bc, ac, abc) >= n) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(ans);
    }
};