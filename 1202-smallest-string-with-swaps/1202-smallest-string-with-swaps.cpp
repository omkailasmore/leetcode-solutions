#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) rank[ra]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, string> groups;
        groups.reserve(n);
        for (int i = 0; i < n; ++i) {
            groups[dsu.find(i)].push_back(s[i]);
        }

        for (auto& [root, chars] : groups) {
            sort(chars.rbegin(), chars.rend());
        }

        for (int i = 0; i < n; ++i) {
            auto& chars = groups[dsu.find(i)];
            s[i] = chars.back();
            chars.pop_back();
        }

        return s;
    }
};
