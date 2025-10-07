#include "Vulkan/Application.h"
#include "Vulkan/Pipeline.h"
#include "Vulkan/Command.h"

#include <assert.h>
#include <stdio.h>

#include <vector>
#include <fstream>
#include <string>

std::vector<char> readFile(const std::string& path) {
	std::ifstream file(path, std::ios::binary | std::ios::ate);
	assert(file.is_open());
	size_t size = (size_t)file.tellg();
	std::vector<char> buffer(size);
	file.seekg(0);
	file.read(buffer.data(), size);
	return buffer;
}

int main() {
	JK::Application app(0, 0, "JK AI");
	VkShaderModule shaderModule;

	auto spirvCode = readFile("test.spv");

	VkShaderModuleCreateInfo modInfo{};
	modInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	modInfo.codeSize = spirvCode.size();
	modInfo.pCode = reinterpret_cast<const uint32_t*>(spirvCode.data());

	assert(vkCreateShaderModule(app.API(), &modInfo, nullptr, &shaderModule) == VK_SUCCESS);

	VkDeviceMemory in, out;

	VkBufferCreateInfo info{};
	info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	info.pNext = nullptr;
	info.flags = 0;
	info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
	info.size = 100 * sizeof(float);
	info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	VkBuffer buffers[2];  // in and out buffers
	assert(vkCreateBuffer(app.API(), &info, nullptr, &buffers[0]) == VK_SUCCESS);
	assert(vkCreateBuffer(app.API(), &info, nullptr, &buffers[1]) == VK_SUCCESS);

	VkMemoryRequirements req;
	vkGetBufferMemoryRequirements(app.API(), buffers[0], &req);

	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.pNext = nullptr;
	allocInfo.allocationSize = req.size;

	VkPhysicalDeviceMemoryProperties memProperties;
	vkGetPhysicalDeviceMemoryProperties(app.GPU(), &memProperties);

	for (uint32_t i = 0; i < memProperties.memoryTypeCount; ++i) {
		if ((memProperties.memoryTypes[i].propertyFlags & (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
			== (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
			allocInfo.memoryTypeIndex = i;
			break;
		}
	}

	assert(vkAllocateMemory(app.API(), &allocInfo, nullptr, &in) == VK_SUCCESS);
	assert(vkAllocateMemory(app.API(), &allocInfo, nullptr, &out) == VK_SUCCESS);

	assert(vkBindBufferMemory(app.API(), buffers[0], in, 0) == VK_SUCCESS);
	assert(vkBindBufferMemory(app.API(), buffers[1], out, 0) == VK_SUCCESS);

	JK::Pipeline pipeline(app.API(), shaderModule);
	pipeline.UpdateDescriptorSet(buffers);

	float* arr;
	vkMapMemory(app.API(), in, 0, 100 * sizeof(float), 0, reinterpret_cast<void**>(&arr));
	arr[0] = 1.0f;
	arr[1] = 2.0f;
	arr[2] = 3.0f;

	float* res;
	vkMapMemory(app.API(), out, 0, 100 * sizeof(float), 0, reinterpret_cast<void**>(&res));

	JK::Command cmd(app);

	cmd.Record(pipeline.ComputePipeline, pipeline.PipelineLayout, pipeline.DescriptorSet);
	cmd.Submit(app.ComputeQueue());

	vkUnmapMemory(app.API(), in);
	vkUnmapMemory(app.API(), out);

	vkDestroyShaderModule(app.API(), shaderModule, nullptr);
	vkDestroyBuffer(app.API(), buffers[0], nullptr);
	vkDestroyBuffer(app.API(), buffers[1], nullptr);
	vkFreeMemory(app.API(), in, nullptr);
	vkFreeMemory(app.API(), out, nullptr);

	fprintf(stdout, "%.2f, %.2f, %.2f\n", res[0], res[1], res[2]);

	return 0;
}