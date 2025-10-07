// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_PATHFINDER_GRID_2D_H)
#define JK_PATHFINDER_GRID_2D_H

#include <cuda_runtime.h>
#include <device_launch_parameters.h>

#include <cmath>
#include "IndexHeap.h"

namespace JK {


	struct GridState {
		// negative g value represents visited and blocked grid
		float g_v = 0.0f, h_v;
		uint32_t JumpPointState = 0u;
	};

	__global__ void SetJumpPoints(GridState* p_gridStates, const uint32_t ROW_S, const uint32_t COLUMN_S) {
		uint32_t row = blockDim.y * blockIdx.y + threadIdx.y;
		uint32_t column = blockDim.x * blockIdx.x + threadIdx.x;
		
	}

#define grid2D Grid2D<DATA_T, ROW_S, COLUMN_S>

	template<class DATA_T, uint32_t ROW_S, uint32_t COLUMN_S>
	class Grid2D {
	public:
		constexpr Grid2D(DATA_T* p_map, const auto p_isBlocked_m);
		constexpr ~Grid2D();
		constexpr uint32_t* SetHeuristic(const auto p_ComputeHeuristic_m) noexcept;
		constexpr uint32_t* Path(uint32_t p_sourceGrid_i, uint32_t p_targetGrid_i) noexcept;
	private:  // static stuff
		static constexpr uint32_t uintMoveX[8] = { 1,      1,      0,     -1, -1,    -1,    0,      1 };
		static constexpr uint32_t uintMoveY[8] = { 0, -COLUMN_S, -COLUMN_S, -COLUMN_S,  0, COL_S, COL_S, COL_S };
	private:
		GridState gridState[ROW_S * COLUMN_S];

		bool pushJumpPoint(uint32_t p_thisGrid_i, uint32_t p_direction_i, uint32_t p_targetGrid_i)
		{
			if (p_direction_i & 1) {  // search diagonally
				for (uint32_t i = p_thisGrid_i + Grid2D::uintMoveX[p_direction_i] + Grid2D::uintMoveY[p_direction_i]; this->gridState[i].g_v > 0.0f; i += Grid2D::uintMoveX[p_direction_i] + Grid2D::uintMoveY[p_direction_i]) {
					if (i == p_targetGrid_i || this->pushJumpPoint(i, p_direction_i + 1) || this->pushJumpPoint(i, p_direction_i - 1));
					else if (this->gridState[i - Grid2D::uintMoveX[d_i]].g_v < 0.0f && this->gridState[i - Grid2D::uintMoveX[d_i] + Grid2D::uintMoveY[d_i]].g_v < 0.0f && this->gridState[i + Grid2D::uintMoveY[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_1[p_direction_i];
					else if (this->gridState[i - Grid2D::uintMoveY[d_i]].g_v < 0.0f && this->gridState[i + Grid2D::uintMoveX[d_i] - Grid2D::uintMoveY[d_i]].g_v < 0.0f && this->gridState[i + Grid2D::uintMoveX[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_2[p_direction_i];
					else  continue;
					this->gridState[i].d |= (1 << p_direction_i);
					update_cell(p_thisGrid_i, i, this->gridState[p_thisGrid_i].g + std::abs(i / COLUMN_S - p_thisGrid_i / COLUMN_S) * SQRT_2);
					return true;
				}
			}
			else if (p_direction_i == 0 || p_direction_i == 4) {  // search horizontally
				for (uint32_t i = p_thisGrid_i + Grid2D::uintMoveX[p_direction_i]; this->gridState[i].g_v >= 0; i += Grid2D::uintMoveX[p_direction_i]) {
					if (i == p_targetGrid_i);
					else if (this->gridState[i + Grid2D::uintMoveX[p_direction_i]].g_v < 0.0f)
						return false;
					else if (this->gridState[i - col].g_v < 0.0f && this->gridState[i - COLUMN_S + Grid2D::uintMoveX[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_1[p_direction_i];
					else if (this->gridState[i + col].g_v < 0.0f && this->gridState[i + COLUMN_S + Grid2D::uintMoveX[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_2[p_direction_i];
					else  continue;
					this->gridState[i].d |= (1 << p_direction_i);
					update_cell(p_thisGrid_i, i, this->gridState[jp_buf].g_v + std::abs(p_thisGrid_i / col - jp_buf / col) * SQRT_2 + std::abs(i - p_thisGrid_i));
					return true;
				}
			}
			else {  // search vertically
				for (uint32_t i = p_thisGrid_i + Grid2D::uintMoveY[p_direction_i]; this->gridState[i].g_v >= 0.0f; i += Grid2D::uintMoveY[p_direction_i]) {
					if (i == p_targetGrid_i);
					else if (this->gridState[i + Grid2D::uintMoveY[p_direction_i]].g_v < 0.0f)
						return false;
					else if (this->gridState[i - 1].g_v < 0.0f && this->gridstate[i - 1 + Grid2D::uintMoveY[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_1[p_direction_i];
					else if (this->gridState[i + 1].g_v < 0.0f && this->gridstate[i + 1 + Grid2D::uintMoveY[d_i]].g_v < 0.0f)
						this->gridState[i].d |= new_d_2[p_direction_i];
					else  continue;
					this->gridState[i].d |= (1 << p_direction_i);
					update_cell(p_thisGrid_i, i, this->gridState[jp_buf].g_v + std::abs(p_thisGrid_i / col - jp_buf / col) * SQRT_2 + std::abs(i - p_thisGrid_i) / col);
					return true;
				}
			} return false;
		}
		JK::IndexHeap<>
	};

	template<class DATA_T, uint32_t ROW_S, uint32_t COLUMN_S>
	constexpr grid2D::Grid2D(DATA_T* p_map, const auto p_isBlocked_m) {
		// Initialize g_v and h_v using Vulkan
		for (uint32_t i = 0; i < ROW_S * COLUMN_S; ++i) {
			if (p_isBlocked_m(i))  // negative g value represents black grid
				this->gridState[i * COLUMN_S + ROW_S].g_v = -1.0f;
		}
	}

	template<class DATA_T, uint32_t ROW_S, uint32_t COLUMN_S>
	constexpr uint32_t* Path(uint32_t p_sourceGrid_i, uint32_t p_targetGrid_i) {
		uint32_t thisGrid_i;
		while (this->iheap.IsEmpty == false) {
			this->iheap >> thisGrid_i;
			for (uint32_t i = 0; i < 8; ++i)
				this->pushJumpPoint(thisGrid_i, i, p_targetGrid_i);
		}
	}

#undef G2D

}

#endif // JK_PATHFINDER_GRID_2D_H
