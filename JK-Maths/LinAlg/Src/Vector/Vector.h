// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_VECTOR_H)
#define JK_VECTOR_H

#include <vulkan/vulkan.hpp>

#include "CompileTime.h"

#define TEMPLATE template<class DATA_T, size_t COLUMN_S>
#define CLASS_NAME Vector<DATA_T, COLUMN_S>

namespace JK {

	template<class DATA_T, size_t COLUMN_S>
	class Vector {
		static_assert(std::is_arithmetic_v<DATA_T>, "Entry type should be numeric type");
	public:
		constexpr Vector(VkDevice p_host, VkDeviceMemory p_memory, VkDeviceSize p_offset, const char* p_shaderNameSPV) noexcept;
		constexpr ~Vector() noexcept;
		constexpr void Clean(VkDevice p_host, VkDeviceMemory p_memory) noexcept;

		constexpr size_t Size() const noexcept { return COLUMN_S; }
		constexpr DATA_T* Data() const noexcept { return &this->data_v[0]; }
		constexpr DATA_T& operator[](const size_t p_data_i) noexcept { return this->data_v[p_data_i]; }

		constexpr Vector operator+(const Vector& p_other) noexcept { vkCmdPushConstants2(,) }
	private:
		char* shaderNameSPV;
		DATA_T data_v[COLUMN_S];
	};

	TEMPLATE constexpr CLASS_NAME::Vector(VkDevice p_host, VkDeviceMemory p_memory, VkDeviceSize p_offset, const char* p_shaderNameSPV) noexcept {
		VkBufferCreateInfo binfo;
		binfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		binfo.pNext = nullptr;
		binfo.flags = 0;
		binfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		binfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
		binfo.size = COLUMN_S * sizeof(data_v);
	}

	TEMPLATE constexpr CLASS_NAME::~Vector() noexcept {

	}

	TEMPLATE constexpr void CLASS_NAME::Clean(VkDevice p_host, VkDeviceMemory p_memory) noexcept {
		VkMemoryUnmapInfo info;
		info.sType = VK_STRUCTURE_TYPE_MEMORY_UNMAP_INFO;
		info.pNext = nullptr;
		info.flags = NULL;
		info.memory = p_memory;

		void* p;
		vkMapMemory2(p_host, &info, &p);
	}

	TEMPLATE 
}

#undef CLASS_NAME
#undef TEMPLATE

#endif // JK_VECTOR_H
