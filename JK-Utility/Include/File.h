// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang

#if !defined(JK_FILE_H)
#define JK_FILE_H

#include <cstdio>

#include "CompileTime.h"

namespace JK {

#define TEMPLATE template <uint32_t MODE_V>
#define CLASS_NAME File<MODE_V>

  // Bitmask of file open modes
  constexpr auto DYNAMIC = uint32_t(0x00000000);
  constexpr auto READ    = uint32_t(0x00000001);
  constexpr auto WRITE   = uint32_t(0x00000002);
  constexpr auto BINARY  = uint32_t(0x00000004);

  // Convert file modes bitmask into stdio like string
  template <class STR_T>
  constexpr auto toStdFileModeStr(const uint32_t p_Mode_v) noexcept -> const STR_T*
  {
     if constexpr (TheSameType<STR_T, char>) {
        switch (p_Mode_v) {
        case READ:         return "r";
        case WRITE:        return "w";
        case READ | WRITE: return "r+";
        default:           return nullptr;
        }
     } else if constexpr (TheSameType<STR_T, wchar_t>) {
        switch (p_Mode_v) {
        case READ:         return L"r";
        case WRITE:        return L"w";
        case READ | WRITE: return L"r+";
        default:           return nullptr;
        }
    } else static_assert(!sizeof(STR_T), "String type must be char or wchar_t");
  }
 
  // Open a file with compile time mode with dynamic name type
  template <class STR_T, uint32_t MODE_V>
  constexpr auto openFile(const STR_T* p_Name_v) noexcept -> FILE*
  {
     if constexpr (TheSameType<STR_T, char>)
        return fopen(p_Name_v, toStdFileModeStr<char>(MODE_V));
     else if constexpr (TheSameType<STR_T, wchar_t>)
        return _wfopen(p_Name_v, toStdFileModeStr<wchar_t>(MODE_V));
     else return nullptr;
  }

  // Open a file with runtime mode with dynamic name type
  template <class STR_T>
  constexpr auto openFile(const STR_T* p_Name_v, const uint32_t p_Mode_v) noexcept -> FILE*
  {
     if constexpr (TheSameType<STR_T, char>)
        return fopen(p_Name_v, toStdFileModeStr<char>(p_Mode_v));
     else if constexpr (TheSameType<STR_T, wchar_t>)
        return _wfopen(p_Name_v, toStdFileModeStr<wchar_t>(p_Mode_v));
     else return nullptr;
  }

  template <class DATA_T>
  constexpr auto parseArg(char* p_FmtSubStr, DATA_T p_Data_v) noexcept -> char*
  {
     using _T = DATA_T;
     p_FmtSubStr[0] = '%';
     if constexpr (TheSameType<_T, char>) {
        p_FmtSubStr[1] = 'c';
        return p_FmtSubStr + 2;
     }
     if constexpr (TheSameType<_T, signed char>) {
        p_FmtSubStr[1] = 'h';
        p_FmtSubStr[2] = 'h';
        p_FmtSubStr[3] = 'i';
        return p_FmtSubStr + 4;
     }
     if constexpr (TheSameType<_T, unsigned char>) {
        p_FmtSubStr[1] = 'h';
        p_FmtSubStr[2] = 'h';
        p_FmtSubStr[3] = 'u';
        return p_FmtSubStr + 4;
     }
     if constexpr (TheSameType<_T, short>) {
        p_FmtSubStr[1] = 'h';
        p_FmtSubStr[2] = 'i';
        return p_FmtSubStr + 3;
     }
     if constexpr (TheSameType<_T, unsigned short>) {
        p_FmtSubStr[1] = 'h';
        p_FmtSubStr[2] = 'u';
        return p_FmtSubStr + 3;
     }
     if constexpr (TheSameType<_T, int>) {
        p_FmtSubStr[1] = 'i';
        return p_FmtSubStr + 2;
     }
     if constexpr (TheSameType<_T, unsigned int>) {
        p_FmtSubStr[1] = 'u';
        return p_FmtSubStr + 2;
     }
     if constexpr (TheSameType<_T, long>) {
        p_FmtSubStr[1] = 'l';
        p_FmtSubStr[2] = 'i';
        return p_FmtSubStr + 3;
     }
     if constexpr (TheSameType<_T, unsigned long>) {
        p_FmtSubStr[1] = 'l';
        p_FmtSubStr[2] = 'u';
        return p_FmtSubStr + 3;
     }
     if constexpr (TheSameType<_T, long long>) {
        p_FmtSubStr[1] = 'l';
        p_FmtSubStr[2] = 'l';
        p_FmtSubStr[3] = 'i';
        return p_FmtSubStr + 4;
     }
     if constexpr (TheSameType<_T, unsigned long long>) {
        p_FmtSubStr[1] = 'l';
        p_FmtSubStr[2] = 'l';
        p_FmtSubStr[3] = 'u';
        return p_FmtSubStr + 4;
      }
     if constexpr (TheSameType<_T, float>) {
        p_FmtSubStr[1] = 'f';
        return p_FmtSubStr + 2;
     }
     if constexpr (TheSameType<_T, double>) {
        p_FmtSubStr[1] = 'l';
        p_FmtSubStr[2] = 'f';
        return p_FmtSubStr + 3;
     }
     if constexpr (TheSameType<_T, const char*>) {
        p_FmtSubStr[1] = 's';
        return p_FmtSubStr + 2;
     }
     if constexpr (std::is_pointer_v<_T>) {
        p_FmtSubStr[1] = 'p';
        return p_FmtSubStr + 2;
     }
  }

  template <Uint_c auto STR_S, class... DATA_T>
  constexpr auto toStdFmtStr(char* p_FmtStr, DATA_T... p_Data_v) noexcept -> void
  {
     char* fmtStr = p_FmtStr;
     ((fmtStr = parseArg(fmtStr, p_Data_v)), ...);
     fmtStr[0] = '\0';
  }

  // Base class of file to distinguish runtime file mode and compile time file mode

  TEMPLATE class fileBase {
   public:
     static constexpr auto MODE = MODE_V;

   public:
     constexpr auto Mode() const noexcept -> uint32_t { return MODE_V; }

  };

  template <>
  class fileBase<DYNAMIC> {
    public:
      static constexpr auto MODE = DYNAMIC;
    
    public:
      constexpr fileBase(const uint32_t p_Mode_v) noexcept : mode_v(p_Mode_v) {}

      constexpr auto Mode() const noexcept -> uint32_t { return this->mode_v; }

    protected:
      const uint32_t mode_v;
      
  };

  // Actual file class

  TEMPLATE class File : public fileBase<MODE_V> {
   public:
     static constexpr auto MODE = MODE_V;

   public:
     template <class STR_T>
     constexpr File(const STR_T* p_Name_v) noexcept
        requires(MODE_V != DYNAMIC);

     template <class STR_T>
     constexpr File(const STR_T* p_Name_v, const uint32_t p_Mode_v) noexcept
        requires(MODE_V == DYNAMIC);

     constexpr File(File&& p_Other) noexcept
        : fileBase<MODE_V>(p_Other), handle_p(p_Other.handle_p) { p_Other.handle_p = nullptr; }

     constexpr ~File() noexcept;

     File(const File&) = delete;

     constexpr auto operator=(File&&) noexcept -> File;

     auto operator=(const File&) -> File = delete;

     constexpr auto IsGood() const noexcept -> bool { return this->err_v == 0; }

     template <class... INPUT_T>
     constexpr auto Read(INPUT_T&... p_Input_v) const noexcept -> bool
        requires((MODE_V & READ) != 0);

     template <class... OUTPUT_T>
     constexpr auto Write(OUTPUT_T... p_Output_v) const noexcept -> void
        requires((MODE_V & WRITE) != 0);

     template <class... OUTPUT_T>
     constexpr auto FormatWrite(const char* p_FmtStr, OUTPUT_T... p_Output_v) const noexcept -> void
        requires((MODE_V & WRITE) != 0) { fprintf(this->handle_p, p_FmtStr, p_Output_v...); }

   private:
     FILE* handle_p;
     uint32_t err_v = uint32_t(0);

  };

  // Definition

  TEMPLATE template <class STR_T>
  constexpr CLASS_NAME::File(const STR_T* p_Name_v) noexcept
     requires(MODE_V != DYNAMIC)
     : fileBase<MODE_V>(), handle_p(openFile<STR_T, MODE_V>(p_Name_v))
  {
    if (this->handle_p == nullptr) {
       printf("Error: %s opening failed.\n", p_Name_v);
       this->err_v = 1;
    }
  }

  TEMPLATE template <class STR_T>
  constexpr CLASS_NAME::File(const STR_T* p_Name_v, const uint32_t p_Mode_v) noexcept
     requires(MODE_V == DYNAMIC)
     : fileBase<DYNAMIC>(p_Mode_v), handle_p(openFile<STR_T>(p_Name_v, p_Mode_v))
  {
    if (this->handle_p == nullptr) {
      printf("Error: %s opening failed.\n", p_Name_v);
      this->err_v = 1;
    }
  }

  TEMPLATE constexpr CLASS_NAME::~File() noexcept
  {
     if (this->handle_p != nullptr)
        fclose(this->handle_p);
  }

  TEMPLATE constexpr auto CLASS_NAME::operator=(File&& p_Other) noexcept -> File
  {
     this->handle_p = p_Other.handle_p;
     p_Other.handle_p = nullptr;
     return *this;
  }

  TEMPLATE template <class... INPUT_T>
  constexpr auto CLASS_NAME::Read(INPUT_T&... p_Input_v) const noexcept -> bool
    requires((MODE_V & READ) != 0)
  {
     char fmtStr[128];
     toStdFmtStr<128u, INPUT_T...>(fmtStr, p_Input_v...);
     return fscanf(this->handle_p, fmtStr, &p_Input_v...) > 0;
  }

  TEMPLATE template <class... OUTPUT_T>
  constexpr auto CLASS_NAME::Write(OUTPUT_T... p_Output_v) const noexcept -> void
    requires((MODE_V & WRITE) != 0)
  {
     char fmtStr[128];
     toStdFmtStr<128u, OUTPUT_T...>(fmtStr, p_Output_v...);
     fprintf(this->handle_p, fmtStr, p_Output_v...);
  }
  
#undef TEMPLATE
#undef CLASS_NAME

} // namespace JK

#endif // JK_FILE_H
