#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [u, deg] : outDeg) {
            if (deg - inDeg[u] == 1) {
                start = u;
                break;
            }
        }

        vector<vector<int>> route;
        route.reserve(pairs.size());

        auto dfs = [&](auto& self, int u) -> void {
            while (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                self(self, v);
                route.push_back({u, v});
            }
        };

        dfs(dfs, start);
        reverse(route.begin(), route.end());
        return route;
    }
};