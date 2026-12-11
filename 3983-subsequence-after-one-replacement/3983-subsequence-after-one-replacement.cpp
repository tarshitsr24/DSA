class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> pref(n, -1);
        int ti = 0;
        for (int i = 0; i < n; ++i) {
            while (ti < m && t[ti] != s[i]) {
                ++ti;
            }
            if (ti == m) break;
            pref[i] = ti;
            ++ti;
        }

        // Already a subsequence with zero replacements
        if (pref[n - 1] != -1) return true;

        vector<int> suff(n, -1);
        ti = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (ti >= 0 && t[ti] != s[i]) {
                --ti;
            }
            if (ti < 0) break;
            suff[i] = ti;
            --ti;
        }

        for (int i = 0; i < n; ++i) {
            int left = (i == 0) ? -1 : pref[i - 1];
            int right = (i == n - 1) ? m : suff[i + 1];

            bool leftOk = (i == 0) || (left != -1);
            bool rightOk = (i == n - 1) || (right != -1);

            if (leftOk && rightOk && left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};