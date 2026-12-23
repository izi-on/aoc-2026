#include <_stdio.h>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

#define ll long long

ll isqrt(ll n) {
  ll r = (ll) sqrt(n);
  while (r > 0 && r > n / r) r--;
  while (r + 1 < n / (r+1)) r++;
  return r;
}

int main() {
  string inp;
  string seed;
  ll start;
  ll length;

  ll phase = 0;
  while (getline(cin, inp)) {
    string part;
    vector<string> parts;
    stringstream sinp(inp);
    while (getline(sinp, part, ' ')) {
      parts.push_back(part);
    }

    if (phase == 0) {
      seed = parts[1];
    } else if (phase == 1) {
      start = stol(parts[2]);
    } else if (phase == 2) {
      length = stol(parts[2]);
    }
    phase++;
  }

  auto get_letter = [&seed, &length](ll start) -> char {
    while (start > seed.size()) {
      ll segment = start - seed.size();
      ll n = (-1 + isqrt(1 + 4 * segment * 2)) / 2;
      ll offset = start - (n * (n+1) / 2 + seed.size());
      if (offset == 0) {
        offset = n;
        n--;
      }
      start = n + (n + 2 - offset);
    }
    return seed[start - 1];
  };

  string ans = "";
  start += 100000000000000;
  for (ll i = start; i < start + length; i++) {
    ans += get_letter(i);
  }

  cout << ans << endl;

}
