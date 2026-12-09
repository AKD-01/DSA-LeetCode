class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        unordered_map<char, unordered_set<char>> mapping;
        for (const auto& p : mappings) {
            mapping[p[0]].insert(p[1]);
        }
        for (int i = 0; i < n - m + 1; i++) {
            for (int j = 0; j < m; j++) {
                if (s[i + j] != sub[j] &&
                    mapping[sub[j]].find(s[i + j]) == mapping[sub[j]].end()) {
                    break;
                }
                if (j == m - 1) {
                    return true;
                }
            }
        }
        return false;
    }
};