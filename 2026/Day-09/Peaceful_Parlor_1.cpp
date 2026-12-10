#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day09.txt");
  string s;
  vector<string> v;

  while(getline(file, s)){
    v.push_back(s);
  }

  int n = v.size(), m = v[0].size();

  string shapes = "|-F7LJ#";
  vector<int> masks = {5, 10, 6, 12, 3, 9, 0};
  vector<int> cost = {2, 3, 5, 7, 11, 13, 0};

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  vector<vector<int>> possible(n, vector<int>(m));
  queue<pair<int, int>> q;

  for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
      if(v[i][j] == '.'){
        possible[i][j] = 63;
      }
      else{
        possible[i][j] = 1LL << shapes.find(v[i][j]);
      }

      q.push({i, j});
    }
  }

  int connect[4] = {};

  for(int d = 0; d < 4; d++){
    for(int k = 0; k < 7; k++){
      if(masks[k] & (1LL << d)){
        connect[d] |= (1LL << k);
      }
    }
  }

  while(!q.empty()){
    auto [i, j] = q.front();
    q.pop();

    int old = possible[i][j];

    for(int d = 0; d < 4; d++){
      int x = i + dx[d], y = j + dy[d];
      int neighbour = 1LL << 6;

      if(x >= 0 && x < n && y >= 0 && y < m){
        neighbour = possible[x][y];
      }

      int opposite = (d + 2) % 4;

      if(!(neighbour & connect[opposite])){
        possible[i][j] &= ~connect[d];
      }

      if(!(neighbour & ~connect[opposite])){
        possible[i][j] &= connect[d];
      }
    }

    if(old != possible[i][j]){
      for(int d = 0; d < 4; d++){
        int x = i + dx[d], y = j + dy[d];

        if(x >= 0 && x < n && y >= 0 && y < m){
          q.push({x, y});
        }
      }
    }
  }

  int ans = 0;

  for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
      for(int k = 0; k < 6; k++){
        if(possible[i][j] == (1LL << k)){
          ans += cost[k] * (1 + i + 1000 * j);
          break;
        }
      }
    }
  }

  cout << ans;
}