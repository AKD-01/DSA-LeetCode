class Solution {
    static vector<int> toposort(const vector<vector<int>>& before) {  
        int n = before.size();
        vector<vector<int>> after(n);  
        vector<int> need(n), ready; 
        for (int v = 0; v < n; ++v) {
            need[v] = before[v].size();
            for (int u : before[v])
                after[u].push_back(v);
            if (!need[v])
                ready.push_back(v);
        }
        for (int k = 0; k < (int)ready.size(); ++k)  
            for (int v : after[ready[k]])
                if (!--need[v])
                    ready.push_back(v);
        if ((int)ready.size() < n)
            ready.clear();  
        return ready;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i)
            if (group[i] < 0)
                group[i] = m + i;  
        vector<vector<int>> beforeGroups(m + n);  
        for (int i = 0; i < n; ++i)
            for (int j : beforeItems[i])
                if (group[j] != group[i])
                    beforeGroups[group[i]].push_back(group[j]);

        vector<int> items = toposort(beforeItems), groups = toposort(beforeGroups);
        if (items.empty() || groups.empty())
            return {};
        vector<int> rank(m + n);
        for (int r = 0; r < m + n; ++r)
            rank[groups[r]] = r;
        ranges::stable_sort(items, {}, [&](int i) { return rank[group[i]]; });  
        return items;
    }
};