#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> orig_children(n);
        for (int i = 1; i < n; ++i) {
            orig_children[parent[i]].push_back(i);
        }

        vector<int> new_parent = parent;
        vector<int> last_seen[26];

        auto dfs_reparent = [&](auto& self, int u) -> void {
            int ch = s[u] - 'a';
            if (!last_seen[ch].empty()) {
                new_parent[u] = last_seen[ch].back();
            }
            last_seen[ch].push_back(u);

            for (int v : orig_children[u]) {
                self(self, v);
            }

            last_seen[ch].pop_back();
        };

        dfs_reparent(dfs_reparent, 0);

        vector<vector<int>> new_children(n);
        for (int i = 1; i < n; ++i) {
            new_children[new_parent[i]].push_back(i);
        }

        vector<int> ans(n, 1);

        auto dfs_size = [&](auto& self, int u) -> int {
            for (int v : new_children[u]) {
                ans[u] += self(self, v);
            }
            return ans[u];
        };

        dfs_size(dfs_size, 0);
        return ans;
    }
};
