#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day02.txt");
  string s;
    
  while(file >> s){
    int total = 0;
    string pattern = "roygbvroygbv";
    int pos = 0;
    for(int i = 0; i < s.size(); i++){
      char next = s[i];
      int j = pos + 1;
      while(j <= (pos + 6)){
        total++;
        if(pattern[j] == next)  break;
        j++;
      }
      pos = j % 6;
    }
    cout << total;
  }
}