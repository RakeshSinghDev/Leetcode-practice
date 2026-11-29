
class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);

        if (u != v) {
            parent[v] = u;
        }
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto& req : requests) {

            int u = req[0];
            int v = req[1];

            int rootU = find(u);
            int rootV = find(v);

            // Already connected
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool allowed = true;

            // Check every restriction
            for (auto& r : restrictions) {

                int x = find(r[0]);
                int y = find(r[1]);

                if ((x == rootU && y == rootV) ||
                    (x == rootV && y == rootU)) {

                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(rootU, rootV);
            }

            result.push_back(allowed);
        }

        return result;
    }
};
