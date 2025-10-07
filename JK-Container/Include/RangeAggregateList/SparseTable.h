// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang
//
// Sparse talble implementation of range aggrgate list under range query and single updates

#include "../RangeAggregateList.h"

#include <mdspan>

namespace JK {

   template <Uint_c auto PARAM>
   constexpr auto log_2(auto PARAM) noexcept -> decltype(PARAM)
   {
      auto _c = decltype(PARAM)(0);
      while (PARAM) {
         ++_c;
         PARAM >>= 1;
      }
      return _c;
   }

   template <Uint_c auto LIST_S>
   class sparseTableBase {
    public:
      static constexpr 
   };

   template <>
   class sparseTableBase<DYNAMIC_SIZE> {
    public:
      DATA_T

      size_t log2_v = log_2()
   };

#define TEMPLATE template <class DATA_T, Uint_c auto LIST_S, DATA_T ID_V, class AGGREGATER_T, class INVERTER_T>
#define CLASS_NAME RangeAggregateList<DATA_T, LIST_S, ID_V, AGGREGATER_T, INVERTER_T, SINGLE_QUERY_RANGE_UPDATE>

   TEMPLATE class CLASS_NAME {
    private:
      using SIZE_T = decltype(LIST_S);

    public:
      constexpr RangeAggregateList() noexcept
         requries(LIST_S != DYNAMIC_SIZE);

      constexpr RangeAggregateList() noexcept
         requires(LIST_S == DYNAMIC_SIZE);

      constexpr auto Aggregate(SIZE_T p_Begin_i, SIZE_T p_End_i) noexcept -> DATA_T;

      constexpr auto Update(SIZE_T p_Begin_i, SIZE_T p_End_i, const DATA_T& p_Dif_v) noexcept -> void;

    private:
      DATA_T* table_l;
      const AGGREGATER_T& aggregater;
      const INVERTER_T& inverter;

    };

// Definition

   TEMPLATE CLASS_NAME::RangeAggregateList(DATA_T* p_DataList_p, DATA_T* p_Table_p, const AGGREGATER_T& p_Aggregater) noexcept
      : table_l(p_Table_p)
      requires(LIST_S != DYNAMIC_SIZE)
   {
      for (auto j = SIZE_T(0); j < LIST_S; ++j) this->table_l[0][j] = p_DataList_p[j];
      for (auto i = SIZE_T(1); i <= log_2(LIST_S); ++i)
         for (auto j = SIZE_T(0); j < LIST_S; ++j)
            if (j + (1 << i) < LIST_S)
               this->table_l[i][j] = this->table_l[i - 1][j] + this->table_l[i - 1][j + (1 << i)];
   }

   TEMPLATE constexpr auto Aggregate(SIZE_T p_Begin_i, SIZE_T p_End_i) noexcept -> DATA_T
   {
      
   }

   TEMPLATE constexpr auto Update(SIZE_T p_Begin_i, SIZE_T p_End_i, const DATA_T& p_Dif_v) noexcept -> void
   {
      
   }

#undef TEMPLATE
#undef CLASS_NAME

} // namespace JK