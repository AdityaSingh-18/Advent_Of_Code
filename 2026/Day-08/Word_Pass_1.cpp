#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day08.txt");
  string s, seed;
  int start = 0, length = 0;

  while(getline(file, s)){
    if(s.find("Seed: ") == 0){
      seed = s.substr(6);
    }
    else if(s.find("Password start: ") == 0){
      start = stoll(s.substr(16));
    }
    else if(s.find("Password length: ") == 0){
      length = stoll(s.substr(17));
    }
  }

  int k = 1;
  while(seed.size() < start + length - 1){
    string temp = seed.substr(k - 1, k);
    reverse(temp.begin(), temp.end());
    seed += temp;
    k++;
  }

  cout << seed.substr(start - 1, length);
}