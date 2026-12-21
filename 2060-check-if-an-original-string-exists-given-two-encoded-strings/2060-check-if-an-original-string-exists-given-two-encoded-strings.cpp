class Solution {
public:
    unordered_set<int> visited[41][41];

    bool dfs(string& s1, string& s2, int i, int j, int diff) {
        int n = s1.size();
        int m = s2.size();

        // 1. Base condition
        if (i == n && j == m)
            return diff == 0;

        // 2. Memoization
        if (visited[i][j].count(diff))
            return false;

        visited[i][j].insert(diff);

        // 3. Process digits from s1
        if (diff <= 0) {
            int num = 0;

            for (int k = i; k < n && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                if (dfs(s1, s2, k + 1, j, diff + num))
                    return true;
            }
        }

        // 4. Process digits from s2
        if (diff >= 0) {
            int num = 0;

            for (int k = j; k < m && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                if (dfs(s1, s2, i, k + 1, diff - num))
                    return true;
            }
        }

        // 5. Consume a letter from s1
        if (diff < 0 && i < n && isalpha(s1[i])) {
            if (dfs(s1, s2, i + 1, j, diff + 1))
                return true;
        }

        // 6. Consume a letter from s2
        if (diff > 0 && j < m && isalpha(s2[j])) {
            if (dfs(s1, s2, i, j + 1, diff - 1))
                return true;
        }

        // 7. Match actual characters
        if (diff == 0 && i < n && j < m &&
            isalpha(s1[i]) && s1[i] == s2[j]) {

            if (dfs(s1, s2, i + 1, j + 1, 0))
                return true;
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        return dfs(s1, s2, 0, 0, 0);
    }
};