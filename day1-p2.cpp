#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

#define ll long long

using namespace std;

int main() {
  vector<ll> nums(1000);
  ll num;
  while (cin >> num) nums[num]++;
  ll ans = 1;
  for (int i = 0; i < 3; i++) {
    // if you're looking at this and wondering wtf is this, i was just lazy and did the bare minimum changes to make it work from p1
    ll idx = min_element(nums.begin(), nums.end()) - nums.begin();
    if (nums[idx] == 0) {
      nums[idx] = numeric_limits<ll>::max();
      i--;
      continue;
    };
    nums[idx] = numeric_limits<ll>::max();
    ans *= idx;
  }
  cout << ans;
}
