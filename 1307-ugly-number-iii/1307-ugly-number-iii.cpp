class Solution {
public:
    long long LCM(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = LCM(a, b);
        long long bc = LCM(b, c);
        long long ac = LCM(a, c);
        long long abc = LCM(ab, c);

        long long low = 1, high = 2000000000;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / bc - mid / ac
                            + mid / abc;

            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return low;
    }
};