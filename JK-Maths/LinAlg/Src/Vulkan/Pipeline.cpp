// Copyright (c) JK Workshop - All rights reserved

#include "Pipeline.h"

namespace JK {

	Pipeline::Pipeline(VkDevice p_apiHandle, VkShaderModule p_shaderModule) noexcept
		: apiHandle(p_apiHandle) {
		this->createDescriptorLayout();
		this->createPipelineLayout();
		this->createPipeline(p_shaderModule);
		this->createDescriptorPool();
		this->allocDescriptorSets();
	}

	Pipeline::~Pipeline() noexcept {
		vkFreeDescriptorSets(this->apiHandle, this->DescriptorPool, 1, &this->DescriptorSet);
		vkDestroyDescriptorPool(this->apiHandle, this->DescriptorPool, nullptr);
		vkDestroyPipeline(this->apiHandle, this->ComputePipeline, nullptr);
		vkDestroyPipelineLayout(this->apiHandle, this->PipelineLayout, nullptr);
		vkDestroyDescriptorSetLayout(this->apiHandle, this->DescriptorSetLayout, nullptr);
	}

	void Pipeline::UpdateDescriptorSet(VkBuffer* p_buffers) noexcept {
		VkDescriptorBufferInfo info[2]{};
		for (uint32_t i = 0; i < 2; ++i) {
			info[i].buffer = p_buffers[i];
			info[i].offset = 0;
			info[i].range = VK_WHOLE_SIZE;
		}

		VkWriteDescriptorSet write[2]{};
		for (uint32_t i = 0; i < 2; ++i) {
			write[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
			write[i].pNext = nullptr;
			write[i].dstSet = this->DescriptorSet;
			write[i].dstBinding = i;
			write[i].descriptorCount = 1;
			write[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
			write[i].pBufferInfo = &info[i];
		}
		
		vkUpdateDescriptorSets(this->apiHandle, 2, reinterpret_cast<const VkWriteDescriptorSet*>(&write), 0, nullptr);
	}

	void Pipeline::createDescriptorLayout() noexcept {
		VkDescriptorSetLayoutBinding bindings[2]{};
		bindings[0].binding = 0;
		bindings[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		bindings[0].descriptorCount = 1;
		bindings[0].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
		bindings[0].pImmutableSamplers = nullptr;

		bindings[1].binding = 1;
		bindings[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		bindings[1].descriptorCount = 1;
		bindings[1].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
		bindings[1].pImmutableSamplers = nullptr;

		VkDescriptorSetLayoutCreateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
		info.pNext = nullptr;
		info.flags = 0;
		info.bindingCount = 2;
		info.pBindings = bindings;

		assert(vkCreateDescriptorSetLayout(this->apiHandle, &info, nullptr, &this->DescriptorSetLayout) == VK_SUCCESS);
	}

	void Pipeline::createPipelineLayout() noexcept {
		VkPipelineLayoutCreateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		info.pNext = nullptr;
		info.flags = 0;
		info.setLayoutCount = 1;
		info.pSetLayouts = &this->DescriptorSetLayout;
		info.pushConstantRangeCount = 0;
		info.pPushConstantRanges = nullptr;

		assert(vkCreatePipelineLayout(this->apiHandle, &info, nullptr, &this->PipelineLayout) == VK_SUCCESS);
	}

	void Pipeline::createPipeline(VkShaderModule p_shaderModule) noexcept {
		VkPipelineShaderStageCreateInfo stageInfo{};
		stageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
		stageInfo.pNext = nullptr;
		stageInfo.flags = 0;
		stageInfo.module = p_shaderModule;
		stageInfo.pName = "main";
		stageInfo.stage = VK_SHADER_STAGE_COMPUTE_BIT;
		stageInfo.pSpecializationInfo = nullptr;

		VkComputePipelineCreateInfo pipelineInfo{};
		pipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
		pipelineInfo.pNext = nullptr;
		pipelineInfo.stage = stageInfo;
		pipelineInfo.flags = 0;
		pipelineInfo.layout = this->PipelineLayout;

		assert(vkCreateComputePipelines(this->apiHandle, nullptr, 1, &pipelineInfo, nullptr, &this->ComputePipeline) == VK_SUCCESS);
	}

	void Pipeline::createDescriptorPool() noexcept {
		VkDescriptorPoolSize Size[1] = {
			{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 2 }
		};
		VkDescriptorPoolCreateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
		info.pNext = nullptr;
		info.flags = 0;
		info.maxSets = 1;
		info.poolSizeCount = 1;
		info.pPoolSizes = Size;

		assert(vkCreateDescriptorPool(this->apiHandle, &info, nullptr, &this->DescriptorPool) == VK_SUCCESS);
	}

	void Pipeline::allocDescriptorSets() noexcept {
		VkDescriptorSetAllocateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
		info.pNext = nullptr;
		info.pSetLayouts = &this->DescriptorSetLayout;
		info.descriptorPool = this->DescriptorPool;
		info.descriptorSetCount = 1;

		assert(vkAllocateDescriptorSets(this->apiHandle, &info, &this->DescriptorSet) == VK_SUCCESS);
	}

}
