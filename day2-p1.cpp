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
  ll pos = 0;
  char next;
  ll dist = 0;
  while (cin >> next) {
    ll dest = colors[next];
    ll cur = dest - pos;
    if (cur <= 0) {
      cur += 6;
    }
    dist += cur;
    pos = dest;
  }
  cout << dist;
}
