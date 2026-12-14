#include <algorithm>
#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcmSafe(la, lb);
        long long bc = lcmSafe(lb, lc);
        long long ac = lcmSafe(la, lc);
        long long abc = lcmSafe(ab, lc);

        auto countUgly = [&](long long x) -> long long {
            long long res = (x / la) + (x / lb) + (x / lc)
                          - (x / ab) - (x / bc) - (x / ac);
            if (abc > 0) {
                res += x / abc;
            }
            return res;
        };

        long long low = 1;
        long long high = 2000000000LL;
        long long target = n;

        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid) >= target) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }

private:
    static long long lcmSafe(long long x, long long y) {
        long long g = std::gcd(x, y);
        long long q = x / g;
        // Cap at a large sentinel if multiplication would overflow long long
        if (y > 0 && q > (4e18) / y) {
            return 4000000000000000000LL;
        }
        return q * y;
    }
};