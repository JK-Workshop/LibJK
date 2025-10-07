// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_MATRIX_H)
#define JK_MATRIX_H

#include "Vector.h"

#define TEMPLATE template<class ENTRY_T, size_t ROW_S, size_t COLUMN_S>
#define CLASS_NAME Matrix<ENTRY_T, ROW_S, COLUMN_S>

namespace JK {
	template<class ENTRY_T, size_t ROW_S, size_t COLUMN_S>
	class Matrix {
		static_assert(std::is_arithmetic_v<ENTRY_T>, "entry type must be numerical type");
	public:
		constexpr Matrix() noexcept;
		constexpr ~Matrix() noexcept;

		constexpr size_t RowSize() const noexcept { return ROW_S; }
		constexpr size_t ColumnSize() const noexcept { return COLUMN_S; }
		constexpr ENTRY_T* Entry() const noexcept { return static_cast<ENTRY_T*>(this->entry_v); }

		template<bool SELF_WRITE_BACK>
		constexpr std::conditional_t<SELF_WRITE_BACK, void, Matrix> operator+(Matrix& p_other) noexcept;

		template<bool SELF_WRITE_BACK, uint32_t PIVOTING_LV>
		constexpr std::conditional_t<SELF_WRITE_BACK, void, Matrix> GaussianEliminate() noexcept;
	private:
		ENTRY_T entry_v[COLUMN_S * ROW_S];
	};

	TEMPLATE template<bool SELF_WRITE_BACK>
	constexpr std::conditional_t<SELF_WRITE_BACK, void, CLASS_NAME> CLASS_NAME::operator+(CLASS_NAME& p_other) noexcept {

	}

}

#undef CLASS_NAME
#undef TEMPLATE

#endif // JK_MATRIX_H
