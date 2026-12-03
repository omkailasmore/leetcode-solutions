#include <vector>
#include <queue>

using namespace std;

class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& graph, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (int next : graph[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        return order.size() == numNodes ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to ungrouped items (-1)
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // 2. Build both the group graph and the item graph
        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        for (int curr = 0; curr < n; ++curr) {
            int currGroup = group[curr];
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                int prevGroup = group[prev];
                if (prevGroup != currGroup) {
                    groupGraph[prevGroup].push_back(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // 3. Topologically sort both groups and items
        vector<int> groupOrder = topoSort(totalGroups, groupGraph, groupIndegree);
        if (groupOrder.empty()) return {};

        vector<int> itemOrder = topoSort(n, itemGraph, itemIndegree);
        if (itemOrder.empty()) return {};

        // 4. Bucket sorted items into their respective groups
        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // 5. Combine buckets in the sorted group order
        vector<int> result;
        result.reserve(n);
        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
