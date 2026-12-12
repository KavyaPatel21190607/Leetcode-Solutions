class Solution {
public:
    int divide(int dividend, int divisor) {
        if (dividend == INT_MIN && divisor == -1) {
            return INT_MAX;
        }

        bool negative = (dividend < 0) ^ (divisor < 0);

        long long dvd = llabs(static_cast<long long>(dividend));
        long long dvs = llabs(static_cast<long long>(divisor));
        long long quotient = 0;

        while (dvd >= dvs) {
            long long temp = dvs;
            long long multiple = 1;

            // Double temp and multiple while the next doubled value stays <= dvd
            while ((temp << 1) <= dvd) {
                temp <<= 1;
                multiple <<= 1;
            }

            dvd -= temp;
            quotient += multiple;
        }

        return negative ? static_cast<int>(-quotient) : static_cast<int>(quotient);
    }
};