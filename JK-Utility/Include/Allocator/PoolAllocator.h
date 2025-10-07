// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang

#include "../Allocator.h"

namespace JK {

#define TEMPLATE template <Uint_c auto _S>
#define CLASS_NAME VirtualStackAllocator<_S>

   template <Uint_c auto _S>
   class VirtualStackAllocator {
    private:
      using SIZE_T = decltype(_S);

    public:
      using SIZE_TYPE = SIZE_T;
      static constexpr auto SIZE = SIZE_T(_S);

    public:
      constexpr PoolAllocator(const SIZE_T p_Size) noexcept;

      PoolAllocator

      template <class DATA_T>
      constexpr auto Allocate(const DATA_T* p_Position) noexcept -> void;

      template <class DATA_T>
      constexpr auto Deallocate(const DATA_T* p_Position) noexcept -> void;

    private:
      SIZE_T size;

   };

   

} // namespace JK
