// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang

// Test for JK::UnionFindSet. Each testcase starts with integer n, m, meaning
// there are n elements and m operations, followed by m lines, each line be
// either 0, a, b meaning unite a and b or 1, a, b meaning check whether or
// not a and b are in the same set. The result consists multiple lines,, each
// line corresponds to a check, which has an number 0 or1 where 0 means the
// check returns false and 1 means it retures true.

#include <JK-Container/Include/UnionFindSet.h>
#include <JK-Utility/Include/File.h>
#include "Timer.h"

#include <array>
#include <string>
#include <vector>

static constexpr auto TESTCASE_COUNT = size_t(18);

auto TestUnionFindSet() noexcept -> void
{
   auto logFile = JK::File<JK::WRITE>("Test/Log/UnionFindSet.txt");

   for (auto fileIdx = size_t(1); fileIdx <= TESTCASE_COUNT; ++fileIdx) {
      // Paths of input and output files
      const auto inPath = "Test/UnionFindSetCases/in" + std::to_string(fileIdx) + ".txt";
      const auto outPath = "Test/UnionFindSetCases/out" + std::to_string(fileIdx) + ".txt";
      // Handle of input and ouput files
      const auto inFile = JK::File<JK::READ>(inPath.c_str());
      const auto outFile = JK::File<JK::READ>(outPath.c_str());
      if (inFile.IsGood() == false || outFile.IsGood() == false) {
         puts("Error: Test file opening failed.");
         return;
      }
      // Read in data count and operation count
      size_t data_c, op_c;
      inFile.Read(data_c, op_c);
      // Define the data list
      auto data_l = std::make_unique<size_t[]>(data_c);
      for (auto i = size_t(0); i < data_c; ++i)
         data_l[i] = i;

      // Cache into list from input file, avoiding future reading file stall
      struct inCache_t {
         size_t op_v, a, b;
      };
      auto inCache_l = std::make_unique<inCache_t[]>(op_c);
      for (auto i = size_t(0); i < op_c; ++i)
         inFile.Read(inCache_l[i].op_v, inCache_l[i].a, inCache_l[i].b);
      // Cache into list from output file, avoiding future reading file stall
      auto outCache_i = size_t(0);
      auto outCache_l = std::make_unique<size_t[]>(op_c);
      while (outFile.Read(outCache_l[outCache_i]))
         ++outCache_i;
      outCache_i = 0;

      auto iUfs = JK::IdxUnionFindSet<JK::DYNAMIC_SIZE>(data_c);

      { // Test index union find set
         auto timer = ScopedTimer(logFile, std::format("Index union find set testcase {} passed", fileIdx));
         for (auto i = size_t(0); i < op_c; ++i) {
            const auto [op_v, a, b] = inCache_l[i];
            if (op_v == 0) iUfs.Unite(a, b);
            else if (outCache_l[outCache_i++] != iUfs.IsSame(a, b))
               JK_RUNTIME_BREAK();
         }
      }
   }
}
