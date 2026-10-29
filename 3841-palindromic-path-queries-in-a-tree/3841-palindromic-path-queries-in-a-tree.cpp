
class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                                string s, vector<string>& queries) {
        vector<vector<int>> adj(n);
        for (auto &e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        int LOG = 1;
        while ((1 << LOG) <= n) LOG++;

        vector<vector<int>> up(LOG, vector<int>(n, 0));
        vector<int> tin(n), tout(n), depth(n);
        vector<int> bit(n + 2, 0);
        vector<int> mask(n);

        int timer = 0;

        // Iterative DFS avoids stack overflow on a deep tree.
        vector<int> parent(n, -1), order;
        order.reserve(n);
        vector<int> st = {0};
        parent[0] = 0;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tin[u] = ++timer;
            order.push_back(u);

            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                for (int k = 1; k < LOG; k++)
                    up[k][v] = up[k - 1][up[k - 1][v]];
                st.push_back(v);
            }
        }

        // Compute subtree exit times in reverse DFS order.
        vector<int> subEnd(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            subEnd[u] = tin[u];
            for (int v : adj[u]) {
                if (parent[v] == u)
                    subEnd[u] = max(subEnd[u], subEnd[v]);
            }
            tout[u] = subEnd[u];
        }

        auto add = [&](int idx, int val) {
            for (int i = idx; i <= n; i += i & -i)
                bit[i] ^= val;
        };

        auto sum = [&](int idx) {
            int res = 0;
            for (int i = idx; i > 0; i -= i & -i)
                res ^= bit[i];
            return res;
        };

        for (int i = 0; i < n; i++)
            mask[i] = 1 << (s[i] - 'a');

        // A character change toggles the prefix mask
        // for every node in that node's subtree.
        auto rangeUpdate = [&](int l, int r, int val) {
            add(l, val);
            if (r < n) add(r + 1, val);
        };

        for (int u = 0; u < n; u++)
            rangeUpdate(tin[u], tout[u], mask[u]);

        auto isAncestor = [&](int u, int v) {
            return tin[u] <= tin[v] && tout[v] <= tout[u];
        };

        auto lca = [&](int u, int v) {
            if (isAncestor(u, v)) return u;
            if (isAncestor(v, u)) return v;

            for (int k = LOG - 1; k >= 0; k--) {
                if (!isAncestor(up[k][u], v))
                    u = up[k][u];
            }
            return up[0][u];
        };

        vector<bool> ans;

        for (auto &q : queries) {
            stringstream ss(q);
            string op;
            int u, v;
            ss >> op >> u;

            if (op == "update") {
                char c;
                ss >> c;

                int newMask = 1 << (c - 'a');
                int delta = mask[u] ^ newMask;

                rangeUpdate(tin[u], tout[u], delta);
                mask[u] = newMask;
                s[u] = c;
            } else {
                ss >> v;
                int w = lca(u, v);

                int pathMask = sum(tin[u]) ^ sum(tin[v]) ^ mask[w];

                ans.push_back((pathMask & (pathMask - 1)) == 0);
            }
        }

        return ans;
    }
};
