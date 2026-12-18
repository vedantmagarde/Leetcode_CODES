class Solution {
public:
    vector<vector<int>> vis;

    bool dfs(vector<vector<int>>& grid, int r, int c, int& temp) {

        if (r < 0 || c < 0 || r == grid.size() || c == grid[0].size() ||
            vis[r][c] || grid[r][c] == 0)
            return true;

        if (grid[r][c] == 1 && (r == 0 || (r == grid.size() - 1) || c == 0 ||
                                (c == grid[0].size() - 1)))
            return false;

        vis[r][c] = true;
        temp++;

        bool a = dfs(grid, r + 1, c, temp);
        bool b = dfs(grid, r - 1, c, temp);
        bool d = dfs(grid, r, c + 1, temp);
        bool e = dfs(grid, r, c - 1, temp);
        return a && b && d && e;
    }
    int numEnclaves(vector<vector<int>>& grid) {
        vis.resize(grid.size(), vector<int>(grid[0].size(), false));
        int count = 0;
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[0].size(); j++) {
                int temp = 0;
                if (grid[i][j] == 1 && vis[i][j] == false &&
                    dfs(grid, i, j, temp)) {
                    count += temp;
                }
            }
        }
        return count;
    }
};