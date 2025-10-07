// Copyright (c) JK Workshop - All rights Reserved

#include "Application.h"

namespace JK {

	Application::Application(const uint32_t p_width, const uint32_t p_height, const char* p_appName) noexcept {
		//this->createWindow(p_width, p_height, p_appName);
		this->createInstance(p_appName);
		this->selectGPU();
		this->createAPI();
	}

	Application::~Application() noexcept {
		vkDestroyDevice(this->apiHandle, nullptr);
		vkDestroyInstance(this->instanceHandle, nullptr);
		//glfwDestroyWindow(this->windowHandle);
		//glfwTerminate();
	}

	void Application::Run() noexcept {
		//while (glfwWindowShouldClose(this->windowHandle) == false) {
		//	glfwPollEvents();
		//}
	}

	void Application::createWindow(const uint32_t p_width, const uint32_t p_height, const char* p_appName) noexcept {
		//if (glfwInit() == 0) {
		//	JK_RT_BREAK("Error: GLFW initialization failed.\n");
		//	return;
		//}
		//glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		//glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
		//
		//this->windowHandle = glfwCreateWindow(p_width, p_height, p_appName, nullptr, nullptr);
	}

	void Application::createInstance(const char* p_appName) noexcept {
		VkApplicationInfo appInfo{};
		appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
		appInfo.pNext = nullptr;
		appInfo.pApplicationName = p_appName;
		appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.pEngineName = "JK Engine";
		appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.apiVersion = VK_API_VERSION_1_3;

		VkInstanceCreateInfo instInfo{};
		instInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
		instInfo.pNext = nullptr;
		instInfo.pApplicationInfo = &appInfo;
		instInfo.enabledLayerCount = 0;
		instInfo.ppEnabledLayerNames = nullptr;
		//instCreateInfo.ppEnabledExtensionNames = glfwGetRequiredInstanceExtensions(&instCreateInfo.enabledExtensionCount);

		assert(vkCreateInstance(&instInfo, nullptr, &this->instanceHandle) == VK_SUCCESS);
	}

	void Application::selectGPU() noexcept {
		uint32_t gpu_c;
		vkEnumeratePhysicalDevices(this->instanceHandle, &gpu_c, nullptr);
		assert(gpu_c != 0);
		VkPhysicalDevice* gpus = static_cast<VkPhysicalDevice*>(malloc(gpu_c * sizeof(void*)));
		assert(gpus != nullptr);
		vkEnumeratePhysicalDevices(this->instanceHandle, &gpu_c, gpus);
		VkPhysicalDeviceProperties properties;
		for (uint32_t i = 0; i < gpu_c; ++i) {
			vkGetPhysicalDeviceProperties(gpus[i], &properties);
			uint32_t queueFamily_i = this->getQueueFamily_i(gpus[i], VK_QUEUE_COMPUTE_BIT);
			if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU && queueFamily_i != UINT32_MAX) {
				this->gpuHandle = gpus[i];
				this->computeQueueFamily_i = queueFamily_i;
				if constexpr (JK_DEBUG)
					printf("Selected device %s\n", properties.deviceName);
				free(gpus);
				return;
			}
		}
		free(gpus);
		JK_RT_BREAK("Error: no capable GPU selected.\n");
	}

	uint32_t Application::getQueueFamily_i(VkPhysicalDevice p_gpuHandle, const VkQueueFlags p_queueType) noexcept {
		uint32_t queueFamily_c;
		vkGetPhysicalDeviceQueueFamilyProperties(p_gpuHandle, &queueFamily_c, nullptr);
		VkQueueFamilyProperties* queueFamilies = static_cast<VkQueueFamilyProperties*>(malloc(queueFamily_c * sizeof(VkQueueFamilyProperties)));
		assert(queueFamilies != nullptr);
		vkGetPhysicalDeviceQueueFamilyProperties(p_gpuHandle, &queueFamily_c, queueFamilies);
		for (uint32_t i = 0; i < queueFamily_c; ++i) {
			if (queueFamilies[i].queueFlags & p_queueType) {
				free(queueFamilies);
				return i;
			}
		}
		free(queueFamilies);
		return UINT32_MAX;
	}

	void Application::createAPI() noexcept {
		float priority = 1.0f;
		VkDeviceQueueCreateInfo queueCreateInfo{};
		queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		queueCreateInfo.pNext = nullptr;
		queueCreateInfo.flags = 0;
		queueCreateInfo.queueFamilyIndex = this->computeQueueFamily_i;
		queueCreateInfo.queueCount = 1;
		queueCreateInfo.pQueuePriorities = &priority;

		VkPhysicalDeviceFeatures apiFeatures{};

		VkDeviceCreateInfo apiCreateInfo{};
		apiCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
		apiCreateInfo.pNext = nullptr;
		apiCreateInfo.flags = 0;
		apiCreateInfo.pQueueCreateInfos = &queueCreateInfo;
		apiCreateInfo.queueCreateInfoCount = 1;
		apiCreateInfo.pEnabledFeatures = &apiFeatures;
		apiCreateInfo.enabledLayerCount = 0;
		apiCreateInfo.ppEnabledLayerNames = nullptr;
		apiCreateInfo.enabledExtensionCount = 0;
		apiCreateInfo.ppEnabledExtensionNames = nullptr;

		assert(vkCreateDevice(this->gpuHandle, &apiCreateInfo, nullptr, &this->apiHandle) == VK_SUCCESS);

		vkGetDeviceQueue(this->apiHandle, this->computeQueueFamily_i, 0, &this->computeQueueHandle);
	}

}
