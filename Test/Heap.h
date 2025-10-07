// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang
//
// Test file for heap

#include <JK-Container/Include/Heap.h>
#include <JK-Utility/Include/File.h>

#include <filesystem>
#include <format>
#include <print>
#include <string>
#include <vector>

#include "Timer.h"

constexpr auto TESTCASE_COUNT = size_t(1);
const auto DIR = std::filesystem::path("./Test/Heapcases");

auto TestHeap() noexcept -> void
{
   
   const auto logHandle = _wfopen(L"Heap", L"w");

   for (auto file_i = size_t(1); file_i <= TESTCASE_COUNT; ++file_i) {
      const auto inName = DIR / ("in" + std::to_string(file_i) + ".txt");
      const auto outName = DIR / ("out" + std::to_string(file_i) + ".txt");
      const auto inHandle = _wfopen(inName.c_str(), L"r");
      const auto outHandle = _wfopen(outName.c_str(), L"w");

      size_t heap_s, op_c;
      fscanf(inHandle, "%zu%zu", &heap_s, &op_c);
      auto outStr = std::string();
      //
      auto str_l = std::make_unique<std::string[]>(heap_s);
      for (auto i = size_t(0); i < heap_s; ++i)
         fscanf(inHandle, "%s", &str_l[i]);
      // Cache input and output into list, avoiding future reading file stall
      struct inCache_t {
         size_t op_v, i;
         std::string s;
      };
      // Cache input things
      auto inCache_l = std::make_unique<inCache_t[]>(op_c);
      for (auto i = size_t(0); i < op_c; ++i) {
         fscanf(inHandle, "%zu", &inCache_l[i].op_v);
         if (inCache_l[i].op_v == 0)
            fscanf(inHandle, "%zu", &inCache_l[i].i);
         else if (inCache_l[i].op_v == 2)
            fscanf(inHandle, "%zu%s", &inCache_l[i].i, &inCache_l[i].s);
      }
      // Cache output things
      auto outLine_c = size_t(0);
      auto outCache_l = std::array<std::array<char, 128>, >

      fclose(inHandle);
      fclose(outHandle);
   }

   fclose(logHandle);
}
