class Solution {
    public:
    vector<int> parent, rank;

    int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
    }

    void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (rank[a] < rank[b]) swap(a, b);
    parent[b] = a;
    if (rank[a] == rank[b]) rank[a]++;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;

        for (auto& request : requests) {
            int u = find(request[0]);
            int v = find(request[1]);
            bool valid = true;

            for (auto& restriction : restrictions) {
            int x = find(restriction[0]);
            int y = find(restriction[1]);

            if ((x == u && y == v) || (x == v && y == u)) {
                valid = false;
                break;
            }
            }

            result.push_back(valid);
            if (valid) unite(u, v);
            }

            return result;
            }
            };