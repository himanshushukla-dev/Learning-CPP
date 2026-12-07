class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Already fed by a bucket placed to the left
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                // Greedily place bucket to the right so it can help future hamsters
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    buckets++;
                    i += 2; // Bucket is at i + 1; next possible new hamster to check is at i + 2
                    --i;    // Compensate for loop increment
                } else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    buckets++;
                } else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};