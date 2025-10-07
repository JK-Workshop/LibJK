// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_GPI_H)
#define JK_GPI_H

#if !defined(VULKAN_HPP)
#	include <vulkan/vulkan.h>
#endif // VULKAN_HPP

#include <assert.h>
#include "CompileTime.h"

namespace JK {

	class Application final {
	public:
		Application(const uint32_t p_width, const uint32_t p_height, const char* p_appName) noexcept;
		~Application() noexcept;

		void Run() noexcept;

		//GLFWwindow* WindowHandle() noexcept { return this->windowHandle; }
		VkInstance Instance() noexcept { return this->instanceHandle; }
		VkPhysicalDevice GPU() noexcept { return this->gpuHandle; }
		VkDevice API() noexcept { return this->apiHandle; }
		VkQueue ComputeQueue() noexcept { return this->computeQueueHandle; }
		uint32_t ComputeQueue_i() noexcept { return this->computeQueueFamily_i; }
	private:
		//GLFWwindow* windowHandle;
		VkInstance instanceHandle;
		VkPhysicalDevice gpuHandle;
		VkDevice apiHandle;
		VkQueue computeQueueHandle;

		uint32_t computeQueueFamily_i;

		void createWindow(const uint32_t p_width, const uint32_t p_height, const char* p_appName) noexcept;
		void createInstance(const char* p_appName) noexcept;
		void selectGPU() noexcept;
		uint32_t getQueueFamily_i(VkPhysicalDevice p_gpuHandle, const VkQueueFlags p_queueType) noexcept;
		void createAPI() noexcept;
	};

}

#endif //JK_GPI_H
