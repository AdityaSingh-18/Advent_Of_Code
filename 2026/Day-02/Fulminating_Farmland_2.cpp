#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day02.txt");
  string s;
    
  while(file >> s){
    unordered_map<char, int> freq;
    for (int i = 0; i < s.size(); i++) {
      freq[s[i]]++;
    }
    string pattern = "rvbgyo";
    int total = 0, j = 0, count = 6;
    for (int i = 0; i < 6; i++) {
      if(freq[pattern[i]]) {
        total += (freq[pattern[i]] - 1) * 6 + count;
        count = 5;
      }
      else  count--;
    }
    cout << total;
  }
}