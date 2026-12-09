#include <iostream>
#include <string>
#include <vector>

#define ll long long

using namespace std;

int main() {
  string inp;
  ll line = 0;
  vector<string> grid;
  while (getline(cin, inp)) {
    grid.push_back(inp);
  }
  ll count = 0;
  for (int i = 0; i < grid.size(); i++) {
    for (int j = 0; j < grid[0].size(); j++) {
      if (grid[i][j] != '#') continue;

      for (int k = 1; i + k < grid.size() && j + k < grid[0].size(); k++) {
        ll i2 = i + k;
        ll j2 = j + k;
        if (grid[i2][j2] == '#' && grid[i][j2] == '#' && grid[i2][j] == '#') {
          count++;
        }
      }
    }
  }
  cout << count << endl;
}
