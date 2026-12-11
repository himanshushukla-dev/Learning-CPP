#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool isSubsequence(const string& a, const string& b) {
        int i = 0, j = 0;
        while (i < (int)a.size() && j < (int)b.size()) {
            if (a[i] == b[j]) ++i;
            ++j;
        }
        return i == (int)a.size();
    }

    bool canMakeSubsequence(string s, string t) {
        int n = (int)s.size();
        int m = (int)t.size();
        if (n > m) return false;
        if (isSubsequence(s, t)) return true;
        if (n == 1) return true;

        vector<int> pref(n, -1);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) ++j;
            if (j == m) break;
            pref[i] = j;
            ++j;
        }

 
        vector<int> suff(n, -1);
        int k = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (k >= 0 && t[k] != s[i]) --k;
            if (k < 0) break;
            suff[i] = k;
            --k;
        }


        if (suff[1] != -1 && suff[1] >= 1) return true;


        if (pref[n - 2] != -1 && pref[n - 2] <= m - 2) return true;


        for (int i = 1; i <= n - 2; ++i) {
            int leftEnd = pref[i - 1];
            int rightStart = suff[i + 1];
            if (leftEnd != -1 && rightStart != -1 && rightStart - leftEnd >= 2) {
                return true;
            }
        }

        return false;
    }
};