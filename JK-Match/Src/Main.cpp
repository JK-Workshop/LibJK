#include <array>
#include <iostream>
#include <print>
#include <vector>
#include<cstdint>

constexpr auto MOD = int64_t(1000000007);

int n, k;

struct Node {
   int Color_v = int(0);
   bool IsInTree = bool(false);
   bool IsParent = bool(false);
};

auto Node_l = std::array<Node, 100001>{};
std::vector<int> Connection_l[100001];
int64_t Dp[100001][4];
auto Sum = int64_t(0);

void BuildTree(const int p_Root_i, const int p_Parent_i) noexcept
{
   Node_l[p_Root_i].IsInTree = true;
   for (auto i : Connection_l[p_Root_i]) {
      if (Node_l[i].IsInTree == false) {
         Node_l[p_Root_i].IsParent = true;
         BuildTree(i, p_Root_i);
      }
   }
   if (Node_l[p_Root_i].IsParent == false) {
      int ll_Color_v = Node_l[p_Root_i].Color_v;
      if (ll_Color_v != 0) {
         for (auto j = int(1); j <= 3; ++j) {
            if (ll_Color_v != j)
               Dp[p_Root_i][j] = 0;
         }
      }
   }
   if (p_Parent_i != 0) {
      if (Node_l[p_Parent_i].Color_v == 0) {
         Dp[p_Parent_i][1] = Dp[p_Parent_i][1] * ((Dp[p_Root_i][2] + Dp[p_Root_i][3]) % MOD) % MOD;
         Dp[p_Parent_i][2] = Dp[p_Parent_i][2] * ((Dp[p_Root_i][1] + Dp[p_Root_i][3]) % MOD) % MOD;
         Dp[p_Parent_i][3] = Dp[p_Parent_i][3] * ((Dp[p_Root_i][1] + Dp[p_Root_i][2]) % MOD) % MOD;
      } else {
         auto lll_Sum = int64_t(0);
         for (auto j = int(1); j <= 3; ++j) {
            if (Node_l[p_Parent_i].Color_v != j) {
               Dp[p_Parent_i][j] = 0;
               lll_Sum = (lll_Sum + Dp[p_Root_i][j]) % MOD;
            }
         }
         Dp[p_Parent_i][Node_l[p_Parent_i].Color_v] = (Dp[p_Parent_i][Node_l[p_Parent_i].Color_v] * lll_Sum) % MOD;
      }
   } else // ll_i is a root index
      Sum = (((Sum + Dp[p_Root_i][1]) % MOD + Dp[p_Root_i][2]) % MOD + Dp[p_Root_i][3]) % MOD;
}

int main()
{
   std::cin >> n >> k;
   for (auto i = int(1); i <= n; ++i)
      Dp[i][1] = Dp[i][2] = Dp[i][3] = 1;
   int l_x, l_y;
   for (auto i = int(1); i < n; ++i) {
      std::cin >> l_x >> l_y;
      Connection_l[l_x].push_back(l_y);
      Connection_l[l_y].push_back(l_x);
   }
   int l_b, l_c;
   for (auto i = int(1); i <= k; ++i) {
      std::cin >> l_b >> l_c;
      Node_l[l_b].Color_v = l_c;
   }
   for (auto i = int(1); i <= n; ++i) {
      if (Node_l[i].IsInTree == false) {
         BuildTree(i, 0);
      }
   }
   std::print("{}\n", Sum);

   return 0;
}
