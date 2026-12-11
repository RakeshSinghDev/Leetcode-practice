class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();

        if (n > t.size()) return false;

        int p0 = 0;
        int p1 = 0;

        for (char c : t) {

            if (p1 < n && s[p1] == c) {
                p1++;
            }

            p1 = max(p1, p0 + 1);

            if (p0 < n && s[p0] == c) {
                p0++;
            }

            if (p1 == n) return true;
        }

        return false;
    }
};