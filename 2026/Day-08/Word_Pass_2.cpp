#include <bits/stdc++.h>
using namespace std;
#define int long long

int getLength(int k, int n){
  return n + k * (k + 1) / 2;
}

char getChar(const string &seed, int pos){
  int n = seed.size();

  while(pos > n){
    int low = 1, high = 1;
    while(getLength(high, n) < pos){
      high *= 2;
    }

    while(low < high){
      int mid = low + (high - low) / 2;

      if(getLength(mid, n) >= pos)  high = mid;
      else  low = mid + 1;
    }

    int k = low;
    int offset = pos - getLength(k - 1, n);

    pos = 2 * k - offset;
  }

  return seed[pos - 1];
}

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

  start += 100000000000000LL;

  for(int i = 0; i < length; i++){
    cout << getChar(seed, start + i);
  }
}