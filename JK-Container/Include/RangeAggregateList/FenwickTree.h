// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang
//
// Fenwick tree implementation of range aggregate list under range query and single update

#include "../RangeAggregateList.h"

#include <cstdio>

namespace JK {

#define TEMPLATE template <class DATA_T, Uint_c auto LIST_S, DATA_T ID_V, class AGGREGATER_T, class INVERTER_T>
#define CLASS_NAME RangeAggregateList<DATA_T, LIST_S, ID_V, AGGREGATER_T, INVERTER_T, RANGE_QUERY_SINGLE_UPDATE>
   
   TEMPLATE class CLASS_NAME {
    private:
      using SIZE_T = decltype(LIST_S);
      using TREE_T = std::span<DATA_T, LIST_S == DYNAMIC_SIZE ? DYNAMIC_SIZE : static_cast<size_t>(LIST_S + 1)>;

    public:
      using SIZE_TYPE = SIZE_T;
      using DATA_TYPE = DATA_T;
      static constexpr auto IDENTITY = ID_V;
      using AGGREGATER_TPYE = AGGREGATER_T;
      using INVERTER_TYPE = INVERTER_T;

    public:
      constexpr RangeAggregateList(DATA_T* p_DataList_p, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
         requires(LIST_S != DYNAMIC_SIZE);

      constexpr RangeAggregateList(DATA_T* p_DataList_p, DATA_T* p_TreeList_p, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
         requires(LIST_S != DYNAMIC_SIZE);

      constexpr RangeAggregateList(DATA_T* p_DataList_p, SIZE_T p_List_s, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
         requires(LIST_S == DYNAMIC_SIZE);

      constexpr RangeAggregateList(DATA_T* p_DataList_p, DATA_T* p_TreeList_p, SIZE_T p_List_s, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
         requires(LIST_S == DYNAMIC_SIZE);

      constexpr auto Aggregate(SIZE_T p_Begin_i, SIZE_T p_End_i) noexcept -> DATA_T;

      constexpr auto Update(DATA_T& p_DataBefore_v, SIZE_T p_Data_i, const DATA_T& p_DataAfter_v) noexcept -> void;

    private:
      TREE_T tree_l;
      const AGGREGATER_T& aggregater;
      const INVERTER_T& inverter;
   };

   TEMPLATE constexpr CLASS_NAME::RangeAggregateList(DATA_T* p_DataList_p, DATA_T* p_TreeList_p, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
      requires(LIST_S != DYNAMIC_SIZE)
      : tree_l(p_TreeList_p - 1, static_cast<size_t>(LIST_S + 1)), aggregater(p_Aggregater), inverter(p_Inverter)
   {
      // Identity out tree data
      memset(p_TreeList_p, ID_V, LIST_S * sizeof(DATA_T));
      // Initialize tree data
      --p_DataList_p;
      for (auto i = SIZE_T(1); i <= LIST_S; ++i) {
         this->tree_l[i] = this->aggregater(this->tree_l[i], p_DataList_p[i]);
         const auto j = (i & -i) + i;
         if (j <= LIST_S) this->tree_l[j] = this->aggregater(this->tree_l[j], this->tree_l[i]);
      }
   }

   TEMPLATE constexpr CLASS_NAME::RangeAggregateList(DATA_T* p_DataList_p, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
      requires(LIST_S != DYNAMIC_SIZE)
      : tree_l(p_DataList_p - 1, static_cast<size_t>(LIST_S + 1)), aggregater(p_Aggregater), inverter(p_Inverter)
   {
      // Initialize tree data
      for (auto i = SIZE_T(1); i <= LIST_S; ++i) {
         const auto j = (i & -i) + i;
         if (j <= LIST_S) this->tree_l[j] = this->aggregater(this->tree_l[j], this->tree_l[i]);
      }
   }

   TEMPLATE constexpr CLASS_NAME::RangeAggregateList(DATA_T* p_DataList_p, DATA_T* p_TreeList_p, SIZE_T p_List_s, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
      requires(LIST_S == DYNAMIC_SIZE)
      : tree_l(p_TreeList_p - 1, static_cast<size_t>(p_List_s + 1)), aggregater(p_Aggregater), inverter(p_Inverter)
   {
      // Identity out tree data
      memset(p_TreeList_p, ID_V, p_List_s * sizeof(DATA_T));
      // Initialize tree data
      --p_DataList_p;
      for (auto i = SIZE_T(1); i <= p_List_s; ++i) {
         this->tree_l[i] = this->aggregater(this->tree_l[i], p_DataList_p[i]);
         const auto j = (i & -i) + i;
         if (j <= p_List_s) this->tree_l[j] = this->aggregater(this->tree_l[j], this->tree_l[i]);
      }
   }

   TEMPLATE constexpr CLASS_NAME::RangeAggregateList(DATA_T* p_DataList_p, SIZE_T p_List_s, const AGGREGATER_T& p_Aggregater, const INVERTER_T& p_Inverter) noexcept
      requires(LIST_S == DYNAMIC_SIZE)
      : tree_l(p_DataList_p - 1, static_cast<size_t>(p_List_s + 1)), aggregater(p_Aggregater), inverter(p_Inverter)
   {
      // Initialize tree data
      for (auto i = SIZE_T(1); i <= p_List_s; ++i) {
         const auto j = (i & -i) + i;
         if (j <= p_List_s) this->tree_l[j] = this->aggregater(this->tree_l[j], this->tree_l[i]);
      }
   }

   TEMPLATE constexpr auto CLASS_NAME::Aggregate(SIZE_T p_Begin_i, SIZE_T p_End_i) noexcept -> DATA_T
   {
      ++p_End_i;
      DATA_T Res[2] = {ID_V, ID_V};
      // Aggregate from 1 to p_Begin_i on this->tree_l
      while (p_Begin_i) {
         Res[0] = this->aggregater(Res[0], this->tree_l[p_Begin_i]);
         p_Begin_i -= (p_Begin_i & -p_Begin_i);
      }
      // Aggregate from 1 to p_End_i on this->tree_l
      while (p_End_i) {
         Res[1] = this->aggregater(Res[1], this->tree_l[p_End_i]);
         p_End_i -= (p_End_i & -p_End_i);
      }
      return this->aggregater(Res[1], this->inverter(Res[0]));
   }

   TEMPLATE constexpr auto CLASS_NAME::Update(DATA_T& p_DataBefore_v, SIZE_T p_Data_i, const DATA_T& p_DataAfter_v) noexcept -> void
   {
      const auto Dif = this->aggregater(p_DataAfter_v, this->inverter(p_DataBefore_v));
      if constexpr (std::is_move_assignable_v<DATA_T>)
      p_DataBefore_v = std::move(p_DataAfter_v);
      else p_DataBefore_v = const_cast<DATA_T&>(p_DataAfter_v);

      ++p_Data_i;
      while (p_Data_i < this->tree_l.size()) {// p_Data_i <= tree_l.size() - 1
         this->tree_l[p_Data_i] = this->aggregater(this->tree_l[p_Data_i], Dif);
         p_Data_i += (p_Data_i & -p_Data_i);
      }
   }
   
#undef TEMPLATE
#undef CLASS_NAME

} // namespace JK
