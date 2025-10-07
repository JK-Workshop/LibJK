// Copyright (c) JK Workshop - All rights reserved
// Author: Jarry Yang

#if !defined(JK_ARRAY_H)
#define JK_ARRAY_H

#include "CompileTime.h"

namespace JK {

#define TEMPLATE template <class DATA_T, Uint_c auto... ARRAY_S>
#define CLASS_NAME Array<DATA_T, ARRAY_S...>

   template <Uint_c auto _S0, Uint_c auto _S1>
   struct largerType {
      using _T0 = decltype(_S0);
      using _T1 = decltype(_S1);
      static constexpr auto _S = (sizeof(_T0) >= sizeof(_T1) ? _S0 : _S1);
   };

   template <Uint_c auto _S0, Uint_c auto _S1, Uint_c auto... _S_REST>
   struct largestType : largestType<largerType<_S0, _S1>::_S, _S_REST...> {};

   template <Uint_c auto _S0, Uint_c auto _S1>
   struct largestType {
      using _T = largerType<_S0, _S1>;
   };

   TEMPLATE class Array {
    private:
      using SIZE_T = largestType<ARRAY_S...>::_T;
      static constexpr auto SIZE_T SIZE_L[sizeof...(ARRAY_S)] = {ARRAY_S...};
      static constexpr auto DIM_V = sizeof...(ARRAY_S);
      static constexpr auto TOTAL_S = ARRAY_S * ...;

    public:
      using DATA_TYPE = DATA_T;
      using SIZE_TYPE = SIZE_T;
      static constexpr auto SIZE_LIST = SIZE_L;
      static constexpr auto DIMENSION = DIM_V;
      static constexpr auto TOTAL_SIZE = TOTAL_S;

    public:
      JK_NODISCARD constexpr auto Data() noexcept -> DATA_T* { static_cast<DATA_T*>(data_l); }

      template <class... _T>
      constexpr auto operator[](_T... p_Data_i) noexcept -> DATA_T&
         requires(sizeof...(_T) > 0 && TheSameType<_T, SIZE_T>);

      template <class... _T>
      constexpr auto operator[](_T... p_Data_i) const noexcept -> const DATA_T&
         requires(sizeof...(_T) > 0 && TheSameType<_T, SIZE_T>);

    private:
      DATA_T data_l[TOTAL_S];
   };

   // -------------------------------------------- Definition -------------------------------------------- //

      TEMPLATE template <class... _T>
      constexpr auto CLASS_NAME::operator[](_T... p_Data_i) noexcept -> DATA_T&
         requires(sizeof...(_T) > 0 && TheSameType<_T, SIZE_T>)
      {
         auto Sum = SIZE_T(0);
         JK_UNROLL_FULL
		   for (auto i = SIZE_T(0); i < sizeof...(_T) - 1; ++i)
            Sum += p_Data_i...[i] + SIZE_L[i + 1];
         return this->data_l[Sum + p_Data_i...[sizeof...(_T) - 1]];
      }

      TEMPLATE template <class... _T>
      constexpr auto CLASS_NAME::operator[](_T... p_Data_i) const noexcept -> const DATA_T&
         requires(sizeof...(_T) > 0 && TheSameType<_T, SIZE_T>)
      {
         auto Sum = SIZE_T(0);
         JK_UNROLL_FULL
		   for (auto i = SIZE_T(0); i < sizeof...(_T) - 1; ++i)
            Sum += p_Data_i...[i] + SIZE_L[i + 1];
         return this->data_l[Sum + p_Data_i...[sizeof...(_T) - 1]];
      }

#undef CLASS_NAME
#undef TEMPLATE

} // namespace JK

#endif // JK_ARRAY_H
