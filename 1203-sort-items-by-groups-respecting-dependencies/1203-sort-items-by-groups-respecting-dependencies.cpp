
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj, int n) {

        vector<int> indegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int node : adj[i]) {
                indegree[node]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int next : adj[node]) {

                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Cycle detected
        if (order.size() != n) {
            return {};
        }

        return order;
    }


    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items

        for (int i = 0; i < n; i++) {

            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }


        // Step 2: Create two graphs

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);


        // Step 3: Build both graphs

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);

                // Group dependency
                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);
                }
            }
        }


        // Step 4: Topological sort both graphs

        vector<int> itemOrder = topoSort(itemGraph, n);

        vector<int> groupOrder = topoSort(groupGraph, m);


        // Step 5: Check for cycles

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }


        // Step 6: Collect items belonging to each group

        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {

            groupedItems[group[item]].push_back(item);
        }


        // Step 7: Construct final answer using group order

        vector<int> ans;

        for (int g : groupOrder) {

            for (int item : groupedItems[g]) {

                ans.push_back(item);
            }
        }

        return ans;
    }
};
