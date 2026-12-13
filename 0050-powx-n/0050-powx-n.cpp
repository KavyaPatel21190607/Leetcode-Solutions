class Solution {
public:
    double myPow(double x, int n) {
        if (x == 1.0) return 1.0;
        if (x == -1.0) return (n % 2 == 0) ? 1.0 : -1.0;

        long long e = n;
        long double base = x;
        if (e < 0) {
            base = 1.0L / base;
            e = -e;
        }

        long double r = 1.0L;
        while (e > 0) {
            if (e & 1LL) r *= base;
            base *= base;
            e >>= 1;
        }
        return static_cast<double>(r);
    }
};