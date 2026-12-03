
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != adj.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIndegree);
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty())
            return {};

        vector<vector<int>> items(m);

        for (int x : itemOrder) {
            items[group[x]].push_back(x);
        }

        vector<int> ans;

        for (int g : groupOrder) {
            for (int x : items[g]) {
                ans.push_back(x);
            }
        }

        if (ans.size() != n)
            return {};

        return ans;
    }
};
