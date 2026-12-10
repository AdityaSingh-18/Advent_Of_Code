#include <bits/stdc++.h>
using namespace std;
#define int long long

struct VectorHash{
  size_t operator()(const vector<int> &v) const{
    size_t h = 0;

    for(int x : v){
      h ^= hash<int>{}(x) + 0x9e3779b9
           + (h << 6) + (h >> 2);
    }

    return h;
  }
};

int solveRegion(const vector<string> &v){
  int n = v.size(), m = v[0].size();

  vector<int> robots;
  vector<int> dist(n * m, -1);
  vector<array<int, 4>> moves(n * m);

  queue<int> q;

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  // Store robot positions and precompute movements
  for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
      if(v[i][j] == '#') continue;

      int u = i * m + j;

      if(v[i][j] == '@')
        robots.push_back(u);

      if(v[i][j] == 'S'){
        dist[u] = 0;
        q.push(u);
      }

      for(int d = 0; d < 4; d++){
        int x = i + dx[d], y = j + dy[d];

        moves[u][d] = u;

        if(x >= 0 && x < n && y >= 0 && y < m
           && v[x][y] != '#'){
          moves[u][d] = x * m + y;
        }
      }
    }
  }

  // Multi-source BFS from all shelters
  while(!q.empty()){
    int u = q.front();
    q.pop();

    for(int d = 0; d < 4; d++){
      int next = moves[u][d];

      if(dist[next] == -1){
        dist[next] = dist[u] + 1;
        q.push(next);
      }
    }
  }

  for(int u : robots)
    if(dist[u] == -1) return -1;

  // Heuristic for A* search
  auto heuristic = [&](const vector<int> &state){
    int h = 0;

    for(int u : state)
      h = max(h, dist[u]);

    return h;
  };

  using State = tuple<int, int, vector<int>>;

  priority_queue<State, vector<State>, greater<State>> pq;
  unordered_map<vector<int>, int, VectorHash> best;

  best[robots] = 0;
  pq.push({heuristic(robots), 0, robots});

  while(!pq.empty()){
    auto [f, g, state] = pq.top();
    pq.pop();

    if(best[state] != g) continue;

    // All robots are simultaneously in shelters
    if(heuristic(state) == 0)
      return g;

    // Try broadcasting each direction
    for(int d = 0; d < 4; d++){
      unordered_set<int> occupied(state.begin(), state.end());

      // Process robots from front to back
      for(int i = 0; i < state.size(); i++){
        int idx = (d == 1 || d == 2)
                  ? state.size() - 1 - i : i;

        int u = state[idx];
        int next = moves[u][d];

        if(!occupied.count(next)){
          occupied.erase(u);
          occupied.insert(next);
        }
      }

      vector<int> next(occupied.begin(), occupied.end());
      sort(next.begin(), next.end());

      if(next == state) continue;

      int ng = g + 1;

      if(!best.count(next) || ng < best[next]){
        best[next] = ng;
        pq.push({ng + heuristic(next), ng, next});
      }
    }
  }

  return -1;
}

signed main(){
  ifstream file("Day10.txt");
  string s;
  vector<string> v;
  int ans = 1;

  while(getline(file, s)){
    if(!s.empty() && s.back() == '\r')
      s.pop_back();

    if(s.empty()){
      if(v.empty()) continue;

      int moves = solveRegion(v);

      if(moves == -1){
        cout << "No solution";
        return 0;
      }

      ans *= moves;
      v.clear();
    }
    else{
      v.push_back(s);
    }
  }

  if(!v.empty()){
    int moves = solveRegion(v);

    if(moves == -1){
      cout << "No solution";
      return 0;
    }

    ans *= moves;
  }

  cout << ans;
}