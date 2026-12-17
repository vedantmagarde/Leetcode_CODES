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

    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();

        int maxrow = 0, maxcol = 0;
        for (auto& s : stones) {
            maxrow = max(maxrow, s[0]);
            maxcol = max(maxcol, s[1]);
        }

        int offset = maxrow + 1;
        int totalnode = maxrow + maxcol + 2;
        vector<int> par(totalnode, 0);
        vector<int> rank(totalnode, 1);
        vector<bool> used(totalnode, false);

        for (int i = 0; i < totalnode; i++) {
            par[i] = i;
        }

        for (int i = 0; i < n; i++) {
            int r = stones[i][0];
            int c = stones[i][1] + offset;
            Union(par, rank, r, c);
            used[r] = true;
            used[c] = true;
        }

        int comp = 0;
        for (int i = 0; i < totalnode; i++) {
            if (used[i] && i == find(par, i))
                comp++;
        }

        return n - comp;
    }
};