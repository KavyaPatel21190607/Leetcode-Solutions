class Solution {
public:
    int hammingWeight(int n) {
        unsigned u = n;
        int c = 0;
        while (u) { u &= u - 1; c++; }
        return c;
    }
};