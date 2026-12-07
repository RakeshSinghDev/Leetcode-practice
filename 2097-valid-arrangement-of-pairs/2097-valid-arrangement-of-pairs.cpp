class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();

        vector<int> nodes;
        nodes.reserve(2 * n);

        for (auto& p : pairs) {
            nodes.push_back(p[0]);
            nodes.push_back(p[1]);
        }

        // Coordinate compression
        sort(nodes.begin(), nodes.end());
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

        int m = nodes.size();

        vector<vector<int>> adj(m);
        vector<int> degree(m, 0);

        // Build graph
        for (auto& p : pairs) {
            int u = lower_bound(nodes.begin(), nodes.end(), p[0])
                    - nodes.begin();

            int v = lower_bound(nodes.begin(), nodes.end(), p[1])
                    - nodes.begin();

            adj[u].push_back(v);

            degree[u]++;
            degree[v]--;
        }

        // Find starting node
        int start = lower_bound(nodes.begin(), nodes.end(),
                                pairs[0][0]) - nodes.begin();

        for (int i = 0; i < m; i++) {
            if (degree[i] == 1) {
                start = i;
                break;
            }
        }

        vector<int> st, path;

        st.reserve(n + 1);
        path.reserve(n + 1);

        st.push_back(start);

        // Iterative Hierholzer's Algorithm
        while (!st.empty()) {
            int u = st.back();

            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();

                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        vector<vector<int>> ans;
        ans.reserve(n);

        // Construct answer directly in reverse order
        for (int i = path.size() - 1; i > 0; i--) {
            ans.push_back({
                nodes[path[i]],
                nodes[path[i - 1]]
            });
        }

        return ans;
    }
};