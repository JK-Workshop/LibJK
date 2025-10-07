// Copyright (c) JK Workshop - All rights reserved

#include "CompileTime.h"
#include "Heap.h"
#include "UnionFindSet.h"

#include <algorithm>

#include <vulkan/vulkan.h>

namespace JK {

   // Result edge pointer list type
   template <class GRAPH_T>
   using REPL_T = std::conditional_t<
      std::remove_cvref_t<GRAPH_T>::VERTEX_COUNT == std::dynamic_extent,
      std::span<std::remove_cvref_t<GRAPH_T>::EDGE_TYPE*>,
      std::span<std::remove_cvref_t<GRAPH_T>::EDGE_TYPE*, std::remove_cvref_t<GRAPH_T>::VERTEX_COUNT - 1>>;

   // Vertex type to a specific graph type
   template <class GRAPH_T>
   using VERTEX_T = std::remove_cvref_t<GRAPH_T>::VERTEX_TYPE;

   // Edge type to a specific graph type
   template <class GRAPH_T>
   using EDGE_T = std::remove_cvref_t<GRAPH_T>::EDGE_TYPE;

   template <class GRAPH_T, class COMPARATOR_T, class UNION_FIND_T = UnionFindSet<std::remove_cvref_t<GRAPH_T>::VERTEX_COUNT>>
   constexpr auto Kruskal(GRAPH_T&& p_Graph_v, COMPARATOR_T&& p_Comparator_v, const REPL_T<GRAPH_T>& p_ResEdgePtr_l) noexcept -> void
   {
      using SIZE_T = std::remove_cvref_t<GRAPH_T>::SIZE_TYPE;
      using EDGE_T = std::remove_cvref_t<GRAPH_T>::EDGE_TYPE;
      constexpr auto EDGE_C = std::remove_cvref_t<GRAPH_T>::EDGE_COUNT;

      auto UFSet = UNION_FIND_T(p_Graph_v.VertexCount());                                                                                        // Union find set of potentially all vertex indices
      auto SortedEdgeP_l = (EDGE_C == std::dynamic_extent ? std::make_unique<EDGE_T*[]>(p_Grpah_v.EdgeCount()) : std::array<EDGE_T*, EDGE_C>()); // Pointer list to sorted edge objects

      // Fill sorted edge pointer list with edge pointers
      for (auto i = SIZE_T(0); i < p_Graph_v.EdgeCount(); ++i)
         SortedEdgeP_l[i] = &p_Graph_v.EdgeList()[i];

      // Reverse the comparator, used to sort the edge pointer list in reverse order
      const auto rcomp = [](const EDGE_T* p, const EDGE_T* q) -> bool { return !p_Comparitor_v(p, q); };

      // Sort pointers of edges on their weights
      std::sort(&SortedEdgeP_l[0], &SortedEdgeP_l[p_Graph_v.EdgeCount()], rcomp);

      auto ecd = p_Graph_v.VertexCount() - 1; // Count down of edges already added in MST
      for (auto i = p_Graph_v.EdgeCount() - 1; i >= 0; --i) {
         const auto p = SortedEdgeP_l[i];
         const auto a = p->EndVertexIndices()[0];
         const auto b = p->EndVertexIndices()[1];
         if (UFSet.Find(a) != UFSet.Find(b)) {
            UFSet.Unite(a, b);
            p_ResEdgePtr_l[--ecd] = p;
            if (ecd == 0)
               return;
         }
      }
   }

   template <class GRAPH_T, class COMPARATOR_T, class HEAP_T = PtrHeap<VERTEX_T<GRAPH_T>, std::remove_cvref_t<GRAPH_T>::EDGE_COUNT, COMPARATOR_T, HeapImpl_e::BINARY>>
   constexpr auto Prim(GRAPH_T&& p_Graph_v, COMPARATOR_T&& p_Comparator_v, const REPL_T<GRAPH_T>& p_ResEdgePtr_l) noexcept -> void
   {
      using SIZE_T = std::remove_cvref_t<GRAPH_T>::SIZE_TYPE;
      using EDGE_T = std::remove_cvref_t<GRAPH_T>::EDGE_TYPE;
      constexpr auto VERTEX_C = std::remove_cvref_t<GRAPH_T>::VERTEX_COUNT;
      constexpr auto EDGE_C = std::remove_cvref_t<GRAPH_T>::EDGE_COUNT;

      auto pData = (EDGE_C == -1 ? EDGE_T * : std::array<EDGE_T*, EDGE_C>());
      auto pHeap = (EDGE_C == -1 ? HEAP_T(pData.get(), p_Graph_v.EdgeCount(), p_Comparator_v) : HEAP_T(pData.data(), p_Comparator_v));

      const uint8_t* allocPool;
      if constexpr (EDGE_C == -1) {
         allocPool = new uint8_t[p_Graph_v.EdgeCount() * sizeof(EDGE_T*) + p_Graph_v.VertexCount() * sizeof(bool)];
         pData = static_cast<EDGE_T*>(allocPool);
      }

      // Initialize the heap with a random vertex
      auto vp = &p_Graph_v.VertexList()[0];
      auto i = p_Graph_v.VertexCount() - 2;
      do {
         auto p = v->AdjacentEdgePtrList();
         const auto q = v->AdjacentEdgePtrList() + v->AdjacentEdgeCount();
         while (p != q) {
            if (p->EndVertexPtr[0]->Visited() == false || p->EndVertexPtr[1]->Visited() == false)
               pHeap.Push(p);
            ++p;
         }
         const ep = pHeap.Top();
         p_ResEdgePtr_l[i] = ep;
         --i;
         pHeap.Pop();
         const auto ii = ep->EndVertexIdx()[0];
         const auto jj = ep->EndVertexIdx()[1];
         if (p_Graph_v.VertexList() + ii == vp) {
            VMark[ii] = true;
         }
      } while (i >= 0);
   }

   // Boruvka/Sollin GPU computing
   template <class GRAPH_T, class COMPARATOR_T>
   constexpr auto Sollin(GRAPH_T&& p_Graph_v, COMPARATOR_T&& p_Comparator_v, GRAPH_T* const p_ResTree) noexcept -> void
   {
   }

} // namespace JK
