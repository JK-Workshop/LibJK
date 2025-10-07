// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_RANGE_AGGREGATE_LIST_H)
#define JK_RANGE_AGGREGATE_LIST_H

#include "CompileTime.h"

#include <span>
#include <cstdlib>
#include <cstring>

#if defined(_DEBUG)
#include <print>
#endif // _DEBUG

namespace JK {

   constexpr auto SINGLE_QUERY_RANGE_UPDATE = (unsigned int)(0);
   constexpr auto RANGE_QUERY_SINGLE_UPDATE = (unsigned int)(1);
   constexpr auto RANGE_QUERY_RANGE_UPDATE = (unsigned int)(2);

   template <class DATA_T, Uint_c auto LIST_S, DATA_T ID_V, class AGGREGATER_T, class INVERTER_T, unsigned int QUERY_UPDATE_TYPE>
   class RangeAggregateList {};

} // namespace JK

#include "RangeAggregateList/FenwickTree.h"
#include "RangeAggregateList/SparseTable.h"
#include "RangeAggregateList/SegmentTree.h"

#endif // JK_RANGE_AGGREGATE_LIST_H
