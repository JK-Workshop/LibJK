// Copyright (c) JK Workshop - All rights reserved

#include <mdspan>
#include <memory>
#include <queue>
#include <span>

#define CANDIDATE_T typename MDSPAN_T::element_type
#define CANDIDATE_C MDSPAN_T::static_extent(0)

namespace JK {

   template <class MDSPAN_T, class QUEUE_T>
   constexpr auto StableMatch(const std::array<MDSPAN_T, 2>& p_PrefTab, const std::span<CANDIDATE_T, CANDIDATE_C>& p_Res_l) noexcept -> void
   {
      // MDSPAN_T checks
      static_assert(std::is_same_v<typename MDSPAN_T::size_type, CANDIDATE_T>, "Size type of preference table should be same as cadidate type.");
      static_assert(MDSPAN_T::rank() == 2, "Preference table should be two dimensional.");
      static_assert(MDSPAN_T::static_extent(1) == CANDIDATE_C, "Preference table should be square, i.e. size of rows equals columns.");
      // QUEUE_T checks

      using CandidateList_t = std::conditional_t<Candidate_c == std::dynamic_extent, std::unique_ptr<CANDIDATE_T[]>, std::array<CANDIDATE_T, CANDIDATE_C>>;
      // using CandidateList2D_t = std::conditional_t<Candidate_c == std::dynamic_extent, >

      auto l_IndexQueue = QUEUE_T(CANDIDATE_C);
      CandidateList_t l_TempProposorIndex_l;
      auto l_HashAcceptor = std::array<std::array<CANDIDATE_T, CANDIDATE_C>, CANDIDATE_C>();

      if constexpr (CANDIDATE_C == std::dynamic_extent)
         l_TempProposorIndex_l = std::make_unique<CANDIDATE_T[]>(p_PrefTab[0].extent(0));
      for (auto i = p_PrefTab[0].extent(0) - 1; i != 0; --i) {
         p_Res_l[i] = -1;
         l_IndexQueue.Push(i);
         l_TempProposorIndex_l[i] = p_PrefTab[0].extent(0);
         for (auto j = p_PrefTab[0].extent(0) - 1; j != 0; --j)
            l_HashAcceptor[i][j] = j;
      }

      while (!l_IndexQueue.IsEmpty()) {
         auto i = l_IndexQueue.Front();
         ++p_Res_l[i];
         auto l_TempAcceptor_i = p_PrefTab[0][i, p_Res_l[i]];
         if (p_PrefTab[1][l_TempAcceptor_i, l_HashAcceptor[l_TempAcceptor_i][i]] < l_TempProposorIndex_l[l_TempAcceptor_i]) {
            l_IndexQueue.Push(l_TempProposorIndex_l[l_TempAcceptor_i]);
            l_TempProposorIndex_l[l_TempAcceptor_i] = i;
            l_IndexQueue.Pop();
         }
      }

      for (auto i = p_PrefTab[0].extent(0) - 1; i != 0; --i)
         p_Res_l[i] = p_PrefTab[0][i, p_Res_l[i]];
   }

} // namespace JK

#undef CANDIDATE_T
#undef CANDIDATE_C
