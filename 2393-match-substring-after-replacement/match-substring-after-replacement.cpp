#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        if (m > n) return false;

        bool canMap[256][256] = {false};
        for (const auto& pair : mappings) {
            canMap[static_cast<unsigned char>(pair[0])][static_cast<unsigned char>(pair[1])] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char c = sub[j];
                unsigned char t = s[i + j];
                if (c != t && !canMap[c][t]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};