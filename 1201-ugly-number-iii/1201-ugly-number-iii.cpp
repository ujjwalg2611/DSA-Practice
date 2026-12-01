class Solution {
public:
    using ll = long long;
    int nthUglyNumber(int n, int a, int b, int c) {
        ll lab = lcm((ll)a, (ll)b);
        ll lac = lcm((ll)a, (ll)c);
        ll lbc = lcm((ll)b, (ll)c);
        ll labc = lcm(lab, (ll)c);

        auto countUgly = [&](ll x) -> ll {
            return x / a + x / b + x / c - x / lab - x / lac - x / lbc +
                   x / labc;
        };

        ll lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (countUgly(mid) >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return (int)lo;
    }
};