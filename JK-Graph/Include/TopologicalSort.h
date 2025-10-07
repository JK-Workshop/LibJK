// Copyright (c) JK Workshop - All rights reserved

#include "CompileTime.h"

namespace JK {

   template <class GRAPH_T>
   struct VertexEdgePair {
       typename std::remove_cvref_t<GRAPH_T>::VERTEX_TYPE* Vertex_p;
       typename std::remove_cvref_t<GRAPH_T>::EDGE_TYPE* Edge_p;
   };

   template <class GRAPH_T>
   constexpr auto TopologicalSort(GRAPH_T&& p_Graph_v, void* const p_ResList_p) noexcept -> void
   {
      using SIZE_T = std::remove_cvref_t<GRAPH_T>::SIZE_TYPE;
      using EDGE_T = std::remove_cvref_t<GRAPH_T>::EDGE_TYPE;
      using VERTEX_T = std::remove_cvref_t<GRAPH_T>::VERTEX_TYPE;
      constexpr auto VERTEX_C = SIZE_T(std::remove_cvref_t<GRAPH_T>::VERTEX_COUNT);
      constexpr auto EDGE_C = SIZE_T(std::remove_cvref_t<GRAPH_T>::EDGE_COUNT);

      auto l_Component_c = SIZE_T(0);

      for (auto i = SIZE_T(0); i < p_Graph_v.VertexCount(); ++i) {
         if (p_Graph_v.VertexList()[i].Indegree() == 0) {
            p_ResList_p[l_Component_c++] = VERTEX_C == std::dynamic_extent ? p_Graph_v.get() + i : p_Graph_v.data() + i;
         }
      }
   }

} // namespace JK
