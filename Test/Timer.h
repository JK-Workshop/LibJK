#pragma once

#include <chrono>
#include <print>
#include <string>

#include "JK-Utility/Include/File.h"

namespace ch = std::chrono;

class ScopedTimer {
 private:
   class timer_t {
    public:
      timer_t() noexcept
         : start(ch::high_resolution_clock::now())
      {
      }

      auto Elapsed() const -> float
      {
         return ch::duration_cast<ch::microseconds>(ch::high_resolution_clock::now() - start).count() * 0.001f * 0.001f;
      }

      auto ElapsedMillis() -> float const
      {
         return ch::duration_cast<ch::microseconds>(ch::high_resolution_clock::now() - start).count() * 0.001f;
      }

    private:
      ch::time_point<ch::high_resolution_clock> start;
   };

 public:
   ScopedTimer(JK::File<JK::WRITE>& file, const std::string& name)
      : file(file), name(name) {}

   ~ScopedTimer()
   {
      float time = timer.ElapsedMillis();
      this->file.FormatWrite("%s - %f ms.\n", name.c_str(), time);
   }

 private:
   timer_t timer = timer_t();
   JK::File<JK::WRITE>& file;
   const std::string& name;
};