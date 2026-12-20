class Solution {
public:
    vector<vector<int>> dir = {{0, 1}, {0, -1}, {1, 0},  {-1, 0},
                               {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int r = grid.size();
        int c = grid[0].size();

        vector<vector<bool>> vis(r, vector<bool>(c, false));

        if (grid[0][0] == 1 || grid[r - 1][c - 1] == 1)
            return -1;

        auto isSafe = [&](int row, int col) {
            return row >= 0 && col >= 0 && row < r && col < c;
        };

        queue<pair<int, int>> q;
        q.push({0, 0});
        vis[0][0] = true;

        int len = 0;
        while (not q.empty()) {
            int size = q.size();
            len++;

            while (size--) {
                auto curr = q.front();
                q.pop();

                if (curr.first == r - 1 && curr.second == c - 1)
                    return len;

                for (auto& d : dir) {
                    int i = curr.first + d[0];
                    int j = curr.second + d[1];

                    if (isSafe(i, j) && grid[i][j] == 0 && vis[i][j] == false) {
                        q.push({i, j});
                        vis[i][j] = true;
                    }
                }
            }
        }
        return -1;
    }
};