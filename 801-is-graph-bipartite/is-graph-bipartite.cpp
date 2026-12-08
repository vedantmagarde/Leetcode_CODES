class Solution {
public:
    int find(vector<int>& par, int x) {
        return par[x] = par[x] == x ? x : find(par, par[x]);
    }

    void Union(vector<int>& par, vector<int>& rank, int a, int b) {
        a = find(par, a);
        b = find(par, b);

        if (a == b)
            return;
        if (rank[a] >= rank[b]) {
            rank[a]++;
            par[b] = a;
        } else {
            rank[b]++;
            par[a] = b;
        }
    }
    bool isBipartite(vector<vector<int>>& graph) {
        int v = graph.size();
        vector<int> par(v);
        vector<int> rank(v, 1);

        for (int i = 0; i < v; i++) {
            par[i] = i;
        }

        set<pair<int, int>> st;
        for (int i = 0; i < v; i++) {

            // if (graph[i].size() == graph.size() - 1)
            //     return false;
            for (int j = 0; j + 1 < graph[i].size(); j++) {

                if (find(par, i) == find(par, graph[i][j]))
                    return false;

                Union(par, rank, graph[i][j], graph[i][j + 1]);

                // if (flag)
                //     return false;
            }
        }

        return true;
    }
};