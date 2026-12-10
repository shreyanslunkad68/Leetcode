class Solution {
public:
    vector<int> parent, size;
    bool isvalid(int nr, int nc, int n){
        return (nr>=0 && nc>=0 && nr<n && nc<n);
    }

    int find(int x){
        if(parent[x]==x){
            return x;
        }
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b){
        int pa = find(a);
        int pb = find(b);

        if(pa==pb) return;

        if(size[pa]<size[pb]){
            swap(pa, pb);
        }

        parent[pb] = pa;
        size[pa]+=size[pb];
    }

    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};

        parent.resize(n*n);
        for(int i=0; i<n*n; i++) parent[i] = i;

        size.resize(n*n, 1);

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(grid[i][j] == 0) continue;
                for(int k=0; k<4; k++){
                    int nr = i+dr[k];
                    int nc = j+dc[k];

                    if(isvalid(nr, nc, n) && grid[nr][nc]==1){
                        int u = i*n + j;
                        int v = nr*n + nc;

                        unite(u, v);
                    }
                }
            }
        }
        int ans = 0;

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(grid[i][j]==1){
                    ans = max(ans, size[find(i*n+j)]);
                    continue;
                }

                unordered_set<int> components;

                for(int k=0; k<4; k++){
                    int nr = i + dr[k];
                    int nc = j + dc[k];

                    if(isvalid(nr, nc, n) && grid[nr][nc]==1){
                        components.insert(find(nr*n+nc));
                    }
                }

                int area = 1;

                for(auto it: components){
                    area+=size[it];
                }

                ans = max(ans, area);
            }
        }
        return ans;
    }
};