class Solution {
public:
    void fun(int n, int k, vector<int>& temp, vector<vector<int>>& ans) {
        if (temp.size() == k) {
            ans.push_back(temp);
            return;
        }

        for (int i = 1; i <= n; i++) {
            if (temp.empty() || i > temp.back()) {
                temp.push_back(i);
                fun(n, k, temp, ans);
                temp.pop_back();
            }
        }
    }
    vector<vector<int>> combine(int n, int k) {
        vector<int> temp;
        vector<vector<int>> ans;
        fun(n, k, temp, ans);
        return ans;
    }
};