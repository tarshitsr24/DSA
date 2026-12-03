
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Build connected components
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group indices and characters
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 3: Sort characters in each component
        for (auto &it : groups) {
            vector<int>& indices = it.second;

            vector<char> chars;

            for (int idx : indices) {
                chars.push_back(s[idx]);
            }

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            // Step 4: Place smallest characters at smallest indices
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
