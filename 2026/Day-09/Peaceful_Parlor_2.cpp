#include <bits/stdc++.h>
using namespace std;
#define int long long

struct DSU{
  vector<int> p, sz;

  DSU(int n): p(n), sz(n, 1){
    iota(p.begin(), p.end(), 0);
  }

  int find(int x){
    return p[x] == x ? x : p[x] = find(p[x]);
  }

  void unite(int a, int b){
    a = find(a);
    b = find(b);

    if(a == b) return;

    if(sz[a] < sz[b]) swap(a, b);

    p[b] = a;
    sz[a] += sz[b];
  }
};

vector<pair<int, int>> edges;
vector<vector<int>> adj;

bool solve(vector<int> &state){
  int n = adj.size();

  while(true){
    queue<int> q;

    for(int u = 0; u < n; u++)
      q.push(u);

    // Local constraint propagation
    while(!q.empty()){
      int u = q.front();
      q.pop();

      int on = 0, unknown = 0;

      for(int e : adj[u]){
        on += state[e] == 1;
        unknown += state[e] == -1;
      }

      if(on > 2 || on + unknown < 2)
        return false;

      if(unknown && (on == 2 || on + unknown == 2)){
        int val = (on == 2 ? 0 : 1);

        for(int e : adj[u]){
          if(state[e] != -1) continue;

          state[e] = val;

          auto [a, b] = edges[e];
          q.push(a == u ? b : a);
        }
      }
    }

    // Detect premature loops and disconnected components
    DSU dsu(n), available(n);

    for(int e = 0; e < edges.size(); e++){
      auto [a, b] = edges[e];

      if(state[e] != 0)
        available.unite(a, b);

      if(state[e] == 1){
        if(dsu.find(a) == dsu.find(b)){
          return dsu.sz[dsu.find(a)] == n;
        }

        dsu.unite(a, b);
      }
    }

    if(available.sz[available.find(0)] != n)
      return false;

    bool changed = false;

    // Prevent smaller closed loops
    for(int e = 0; e < edges.size(); e++){
      if(state[e] != -1) continue;

      auto [a, b] = edges[e];

      int r = dsu.find(a);

      if(r == dsu.find(b) && dsu.sz[r] < n){
        state[e] = 0;
        changed = true;
      }
    }

    if(!changed) break;
  }

  // Choose the most constrained undecided tile
  int best = -1, score = LLONG_MAX;

  for(int u = 0; u < n; u++){
    int on = 0, unknown = 0, e = -1;

    for(int k : adj[u]){
      if(state[k] == 1) on++;

      if(state[k] == -1){
        unknown++;
        e = k;
      }
    }

    if(e == -1) continue;

    int need = 2 - on;

    int ways = (need == 1)
      ? unknown
      : unknown * (unknown - 1) / 2;

    if(ways < score){
      score = ways;
      best = e;
    }
  }

  if(best == -1) return false;

  // Backtracking
  for(int val : {1, 0}){
    auto next = state;
    next[best] = val;

    if(solve(next)){
      state.swap(next);
      return true;
    }
  }

  return false;
}

signed main(){
  ifstream file("Day09.txt");
  string s;
  vector<string> v;

  while(getline(file, s)){
    v.push_back(s);
  }

  if(v.empty()) return 0;

  int n = v.size(), m = v[0].size();

  string shapes = "|-F7LJ";
  vector<int> masks = {5, 10, 6, 12, 3, 9};
  vector<int> cost = {2, 3, 5, 7, 11, 13};

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  vector<vector<int>> id(n, vector<int>(m, -1));
  vector<pair<int, int>> pos;

  // Assign an ID to every trace tile
  for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
      if(v[i][j] != '#'){
        id[i][j] = pos.size();
        pos.push_back({i, j});
      }
    }
  }

  if(pos.empty()) return 0;

  adj.resize(pos.size());

  vector<int> state;
  vector<array<int, 4>> edgeId(pos.size());

  for(auto &a : edgeId)
    a.fill(-1);

  // Create connections between adjacent tiles
  for(int u = 0; u < pos.size(); u++){
    auto [i, j] = pos[u];

    for(int d : {1, 2}){
      int x = i + dx[d], y = j + dy[d];

      if(x < 0 || x >= n || y < 0 || y >= m)
        continue;

      if(id[x][y] == -1) continue;

      int w = id[x][y];
      int e = edges.size();

      edges.push_back({u, w});
      state.push_back(-1);

      adj[u].push_back(e);
      adj[w].push_back(e);

      edgeId[u][d] = e;
      edgeId[w][(d + 2) % 4] = e;
    }
  }

  // Apply constraints from undamaged traces
  for(int u = 0; u < pos.size(); u++){
    auto [i, j] = pos[u];

    if(v[i][j] == '.') continue;

    int mask = masks[shapes.find(v[i][j])];

    for(int d = 0; d < 4; d++){
      int e = edgeId[u][d];
      int val = (mask >> d) & 1;

      if(e == -1){
        if(val){
          cout << "No solution";
          return 0;
        }

        continue;
      }

      if(state[e] != -1 && state[e] != val){
        cout << "No solution";
        return 0;
      }

      state[e] = val;
    }
  }

  if(!solve(state)){
    cout << "No solution";
    return 0;
  }

  // Reconstruct shapes and calculate printing time
  int ans = 0;

  for(int u = 0; u < pos.size(); u++){
    auto [i, j] = pos[u];

    int mask = 0;

    for(int d = 0; d < 4; d++){
      int e = edgeId[u][d];

      if(e != -1 && state[e] == 1)
        mask |= 1LL << d;
    }

    int k = find(masks.begin(), masks.end(), mask)
            - masks.begin();

    v[i][j] = shapes[k];

    ans += cost[k] * (1 + i + 1000 * j);
  }

  cout << ans;
}