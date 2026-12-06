#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> in_deg, out_deg;

        for (const auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            out_deg[p[0]]++;
            in_deg[p[1]]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, out] : out_deg) {
            if (out - in_deg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<vector<int>> route;
        auto dfs = [&](auto& self, int u) -> void {
            while (!graph[u].empty()) {
                int v = graph[u].back();
                graph[u].pop_back();
                self(self, v);
                route.push_back({u, v});
            }
        };

        dfs(dfs, start);
        reverse(route.begin(), route.end());
        return route;
    }
};
