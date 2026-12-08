#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

#define ll long long

using namespace std;

int main() {
  unordered_map<char, ll> colors = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
  };
  vector<ll> colors_ord = {
    0, 5, 4, 3, 2, 1
  };
  ll dist = 0;
  vector<ll> count(6);
  char next;
  while (cin >> next) {
    count[colors[next]]++;
  }
  ll pos = 6;
  for (auto idx : colors_ord) {
    if (idx == 0) {
      dist += (max(count[idx], 0ll)) * 6;
      continue;
    }
    if (count[idx] == 0) {
      continue;
    } else {
      dist += (6 - (pos - idx)) + (max(count[idx] - 1, 0ll)) * 6;
      pos = idx;
    }
  }
  cout << dist;
}
