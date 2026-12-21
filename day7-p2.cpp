#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>

using namespace std;

#define ll long long

struct Equation {
  int type;
  vector<ll> vars;
  pair<ll,ll> coord;
};

pair<ll,ll> parseCoord(string coord) {
  stringstream scoord(coord);
  vector<string> nums;
  for (int i = 0; i < 2; i++) {
    string num;
    getline(scoord, num, ',');
    nums.push_back(num);
  }
  return {stol(nums[0]), stol(nums[1])};
}

int main() {
  string inp_a;
  vector<string> parts;
  vector<Equation> equations;
  ll var = 0;
  unordered_map<string, ll> word_to_var;

  auto ensure_var = [&word_to_var, &var](string word1)  -> ll {
    if (word_to_var.count(word1) == 0) {
      word_to_var[word1] = var++;
    }
    return word_to_var[word1];
  };

  while (getline(cin, inp_a)) {
    stringstream s_inp(inp_a);
    string part_inp;
    while (getline(s_inp, part_inp, ' ')) {
      parts.push_back(part_inp);
    }

    if (parts[2] == "at") {
      string word1 = parts[0];
      auto var = ensure_var(word1);
      Equation eq{
        0,
        {var},
        parseCoord(parts[3])
      };
      equations.push_back(eq);
    } else if (parts[2] == "between") {
      string word1 = parts[0];
      string word2 = parts[3];
      string word3 = parts[5];
      auto var1 = ensure_var(word1);
      auto var2 = ensure_var(word2);
      auto var3 = ensure_var(word3);
      Equation eq{
        1,
        {var1, var2, var3},
        {-1,-1}
      };
      equations.push_back(eq);
    } else if (parts[3] == "from") {
      string word1 = parts[0];
      string word2 = parts[4];
      auto var1 = ensure_var(word1);
      auto var2 = ensure_var(word2);
      Equation eq{
        2,
        {var1, var2},
        parseCoord(parts[2])
      };
      equations.push_back(eq);
    }

    parts.clear();
  }

  ll n = 2*var;
  vector<vector<ll>> system(2*equations.size(), vector<ll>(n + 1));
  for (int i = 0; i < equations.size(); i++) {
    auto [type, vars, coord] = equations[i];
    switch (type) {
      case 0:
        system[2*i][2*vars[0]] = 1;
        system[2*i][n] = -coord.first;
        system[2*i + 1][2*vars[0] + 1] = 1;
        system[2*i + 1][n] = -coord.second;
      break;
      case 1:
        system[2*i][2*vars[0]] = -2;
        system[2*i][2*vars[1]] = 1;
        system[2*i][2*vars[2]] = 1;
        system[2*i + 1][2*vars[0] + 1] = -2;
        system[2*i + 1][2*vars[1] + 1] = 1;
        system[2*i + 1][2*vars[2] + 1] = 1;
      break;
      case 2:
        system[2*i][2*vars[0]] = -1;
        system[2*i][2*vars[1]] = 1;
        system[2*i][n] = coord.first;
        system[2*i + 1][2*vars[0] + 1] = -1;
        system[2*i + 1][2*vars[1] + 1] = 1;
        system[2*i + 1][n] = coord.second;
      break;
    }
  }

  vector<ll> values(n);
  vector<ll> pivot_row(n+1, -1);
  ll row = 0;
  for (ll col = 0; col < n + 1; col++) {
    ll p = row+1;
    while (p < system.size() && system[p][col] == 0) p++;
    if (p >= system.size()) continue;

    swap(system[row], system[p]);
    pivot_row[col] = row;

    for (ll p2 = p; p2 < system.size(); p2++) {
      if (system[p2][col] == 0) continue;
      ll a = system[row][col];
      ll b = system[p2][col];
      ll g = 0;
      for (ll col2 = col; col2 < n + 1; col2++) {
        system[p2][col2] = a*system[p2][col2] - b*system[row][col2];
        g = (g == 0) ? system[p2][col2] : gcd(g, system[p2][col2]);
      }

      if (g != 0) {
        for (ll col2 = col; col2 < n + 1; col2++) {
          system[p2][col2] /= g;
        }
      }
    }

    row++;
  }

  for (ll col = n-1; col >= 0; col--) {
    if (pivot_row[col] == -1) continue;
    auto eq = system[pivot_row[col]];
    ll s = 0;
    for (ll col2 = col + 1; col2 < n+1; col2++) {
      s += (col2 < n) ? values[col2] * eq[col2] : eq[col2];
    }
    values[col] = -s / eq[col];
  }

  unordered_map<string, pair<ll,ll>> coord_map;
  for (auto& [word, v] : word_to_var) {
    coord_map[word] = {values[2*v], values[2*v + 1]};
  }

  cout << coord_map["X"].first << "," << coord_map["X"].second << endl;
}
