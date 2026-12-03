class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, 
                         vector<int>& indegree, int n) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0)
                    q.push(v);
            }
        }

        if (order.size() != n)
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        
        // Assign a separate group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndegree(n, 0), groupIndegree(m, 0);

        // Build item and group dependency graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sorting
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree, n);
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree, m);

        // Check for cycles
        if (itemOrder.empty() || groupOrder.empty())
            return {};

        // Collect items according to their groups
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Combine items in topologically sorted group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};