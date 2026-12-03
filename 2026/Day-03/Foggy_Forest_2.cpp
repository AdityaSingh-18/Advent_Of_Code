#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day03.txt");
  string s;
  vector<string> v;
  
  while(getline(file, s)){
    v.push_back(s);
  }

  int n = v[0].size(), m = v.size(), count = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m - 1; j++) {
      if(v[i][j] == '#') {
        for(int dx = 0; dx < min(n, m); dx++) {
          for(int dy = 1; dy < min(n, m); dy++) {
            int x1 = i + dx, y1 = j + dy;
            int x2 = i + dy, y2 = j - dx;
            int x3 = i + dx + dy, y3 = j + dy - dx;
            if(x3 < n && y2 >= 0 && y1 < m){
              if(v[x1][y1] == '#' && v[x2][y2] == '#' && v[x3][y3] == '#'){
                count++;
              }
            }
          }
        }
      }
    }
  }

  cout << count;
}