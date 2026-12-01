#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
private:
    long long lcm(long long x, long long y) {
        return (x / std::gcd(x, y)) * y;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        
        long long ab = lcm(A, B);
        long long bc = lcm(B, C);
        long long ac = lcm(A, C);
        long long abc = lcm(ab, C);

        long long low = 1;
        long long high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;
            
            long long count = (mid / A) + (mid / B) + (mid / C)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);

            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return static_cast<int>(low);
    }
};
