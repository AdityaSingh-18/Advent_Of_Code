#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day04.txt");
  string s;
  vector<string> v;
  int count = 0;

  while(getline(file, s)){
    int n = s.size();

    for(int k = 1; k <= n; k++){
      string pattern(k, '?');
      bool valid = true;

      for(int i = 0; i < n; i++){
        if(s[i] == '?')  continue;

        int pos = i % k;
        if(pattern[pos] == '?'){
          pattern[pos] = s[i];
        }
        else if(pattern[pos] != s[i]){
          valid = false;
          break;
        }
      }

      if(valid){
        count += k;
        break;
      }
    }
  }  
  cout << count << "\n";
}