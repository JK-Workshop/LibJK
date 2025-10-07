// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang

#include <JK-Container/Include/RangeAggregateList.h>
#include <JK-Utility/Include/File.h>

#include "Timer.h"

#include <format>

constexpr auto TESTCASE_COUNT = 4;

auto TestRangeAggregateList() noexcept -> void
{
   auto logFile = JK::File<JK::WRITE>("Test/Log/RangeAggregateList.txt");

   for (auto file_i = size_t(1); file_i <= TESTCASE_COUNT; ++file_i) {
      auto inPath = "Test/RangeAggregateListCases/in" + std::to_string(file_i) + ".txt";
      auto outPath = "Test/RangeAggregateListCases/out" + std::to_string(file_i) + ".txt";
      auto inFile = JK::File<JK::READ>(inPath.c_str());
      auto outFile = JK::File<JK::READ>(outPath.c_str());

      size_t data_c, op_c;
      inFile.Read(data_c, op_c);
      // Cache input data
      auto data_l = std::make_unique<int32_t[]>(data_c);
      for (auto i = size_t(0); i < data_c; ++i)
         inFile.Read(data_l[i]);
      struct inCache_t {
         int32_t op_v, i, j;
      };
      auto inCache_l = std::make_unique<inCache_t[]>(op_c);
      for (auto i = size_t(0); i < op_c; ++i)
         inFile.Read(inCache_l[i].op_v, inCache_l[i].i, inCache_l[i].j);
      // Cache output data
      auto outCache_l = std::make_unique<int32_t[]>(op_c);
      auto out_c = size_t(0);
      while (outFile.Read(outCache_l[out_c++]));
      out_c = 0;

      auto treeBuf = std::make_unique<int32_t[]>(data_c);
      auto plus = [](int32_t a, int32_t b) -> int32_t { return a + b; };
      auto invert = [](int32_t a) -> int32_t { return -a; };

      auto list = JK::RangeAggregateList<int32_t, JK::DYNAMIC_SIZE, int32_t(0), decltype(plus), decltype(invert), JK::RANGE_QUERY_SINGLE_UPDATE>(
         data_l.get(), treeBuf.get(), data_c, plus, invert);

      {
         auto timer = ScopedTimer(logFile, std::format("Feniwck tree testcase {} passed", file_i));
         for (auto i = size_t(0); i < op_c; ++i) {
            const auto [a, b, c] = inCache_l[i];
            if (a == 1) list.Update(data_l[b], b, c);
            else if (list.Aggregate(b, c) != outCache_l[out_c++]) {
               printf("Fenwick tree testcase %zu failed.\n", file_i);
               printf("The output NO. %zu is expected to be %i instead of %i.\n", out_c - 1, outCache_l[out_c - 1], list.Aggregate(b, c));
               return;
            }
         }
      }
   }
}