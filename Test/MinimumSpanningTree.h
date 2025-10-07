#include <JK-Graph/Include/MinimumSpanningTree.h>

#include <cstdio>
#include <print>

template <class SIZE_T>
class TestEdge {
 public:
   constexpr TestEdge() noexcept = default;

   constexpr TestEdge(const int p_Weight_v, const std::array<SIZE_T, 2>& p_EndVertexIndex_l) noexcept
      : weight_v(p_Weight_v), endVertexIndex_l(p_EndVertexIndex_l)
   {
   }

   constexpr auto SetWeight(const int p_Weight_v) noexcept -> void { this->weight_v = p_Weight_v; }

   constexpr auto Weight() const noexcept -> int { return this->weight_v; }

   constexpr auto EndVertexIndices() noexcept -> std::array<SIZE_T, 2>& { return this->endVertexIndex_l; }

 private:
   int weight_v = int();
   std::array<SIZE_T, 2> endVertexIndex_l = {static_cast<SIZE_T>(-1), static_cast<SIZE_T>(-1)};
};

template <std::unsigned_integral auto VERTEX_C, std::unsigned_integral auto EDGE_C>
class TestGraph {
 private:
   using SIZE_T = std::conditional_t<sizeof(decltype(VERTEX_C)) < sizeof(decltype(EDGE_C)), decltype(EDGE_C), decltype(VERTEX_C)>;
   using VERTEX_LIST_T = std::conditional_t<VERTEX_C == std::dynamic_extent, std::unique_ptr<SIZE_T[]>, std::array<SIZE_T, VERTEX_C>>;
   using EDGE_LIST_T = std::conditional_t<EDGE_C == std::dynamic_extent, std::unique_ptr<TestEdge<SIZE_T>[]>, std::array<TestEdge<SIZE_T>, EDGE_C>>;

 public:
   using SIZE_TYPE = SIZE_T;
   using EDGE_TYPE = TestEdge<SIZE_T>;
   static constexpr auto VERTEX_COUNT = SIZE_T(VERTEX_C);
   static constexpr auto EDGE_COUNT = SIZE_T(EDGE_C);

 public:
   constexpr TestGraph(const SIZE_T p_Vertex_c) noexcept
      requires(EDGE_C != std::dynamic_extent)
      : vertex_c(p_Vertex_c)
   {
   }

   constexpr TestGraph(const SIZE_T p_Vertex_c, const SIZE_T p_Edge_c) noexcept
      requires(EDGE_C == std::dynamic_extent)
      : vertex_c(p_Vertex_c),
        edge_c(p_Edge_c),
        edge_l(std::make_unique<TestEdge<SIZE_T>[]>(p_Edge_c))
   {
   }

   constexpr auto VertexCount() const noexcept -> SIZE_T { return this->vertex_c; }

   constexpr auto EdgeCount() const noexcept -> SIZE_T { return this->edge_c; }

   constexpr auto EdgeList() noexcept -> EDGE_LIST_T& { return this->edge_l; }

 private:
   EDGE_LIST_T edge_l = EDGE_LIST_T();
   SIZE_T vertex_c = SIZE_T();
   SIZE_T edge_c = SIZE_T();
};

auto Test_MinimumSpanningTree() noexcept -> void
{
   char InName[38] = "Test/MinimumSpanningTreeCases/in#.txt";
   char OutName[39] = "Test/MinimumSpanningTreeCases/out#.txt";
   constexpr auto File_c = size_t(11);
   for (auto i = size_t(0); i < File_c; ++i) {
      InName[32] = static_cast<char>(i + '0');
      OutName[33] = static_cast<char>(i + '0');
      auto in = std::fopen(InName, "r");
      auto out = std::fopen(OutName, "r");
      if (in == nullptr) {
         std::print("File {} failed to be opened.\n", InName);
         return;
      }
      if (out == nullptr) {
         std::print("File {} failed to be opened.\n", OutName);
         return;
      }

      auto n = size_t(), m = size_t();
      auto x = size_t(), y = size_t(), z = size_t();
      std::fscanf(in, "%zu%zu", &n, &m);
      TestGraph<std::dynamic_extent, std::dynamic_extent> testGraph(n, m);
      for (auto j = size_t(0); j < m; ++j) {
         std::fscanf(in, "%zu%zu%zu", &x, &y, &z);
         testGraph.EdgeList()[j].EndVertexIndices()[0] = x;
         testGraph.EdgeList()[j].EndVertexIndices()[1] = y;
         testGraph.EdgeList()[j].SetWeight(z);
      }
      auto mstEdgePtr_l = std::make_unique<TestEdge<size_t>*[]>(n - 1);
      JK::Kruskal(
         testGraph,
         [](const TestEdge<size_t>* a, const TestEdge<size_t>* b) -> bool { return a->Weight() < b->Weight(); },
         mstEdgePtr_l.get());
      auto sum = int(0), res = int();
      for (auto i = size_t(0); i < n - 1; ++i)
          sum += mstEdgePtr_l[i]->Weight();

      std::fscanf(out, "%d", &res);
      if (res == sum)
          std::print("Minimum spanning tree testcase {} passed!\n", i);
      else
          std::print("Minimum spanning tree testcase {} failed!\n", i);

      std::fclose(in);
      std::fclose(out);
   }
}
