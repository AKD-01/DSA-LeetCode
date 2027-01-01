// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int res = 0;
        for (int i = 30; i >= 0; i--) {
            res |= 1 << i;
            if (res > n || isBadVersion(res))
                res ^= 1 << i;
        }

        return ++res;
    }
};