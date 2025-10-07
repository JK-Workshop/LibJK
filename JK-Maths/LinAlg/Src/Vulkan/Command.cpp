// Copyright (c) JK Workshop - All rights reserved

#include "Command.h"

namespace JK {

	Command::Command(JK::Application& p_app) noexcept
		: apiHandle(p_app.API()) {
		this->createCmdPool(p_app.ComputeQueue_i());
		this->allocCmdBuffer();
	}

	Command::~Command() noexcept {
		vkFreeCommandBuffers(this->apiHandle, this->cmdPool, 1, &this->cmdBuffer);
		vkDestroyCommandPool(this->apiHandle, this->cmdPool, nullptr);
	}

	void Command::Record(VkPipeline p_pipeline, VkPipelineLayout p_pipelineLayout, VkDescriptorSet p_descriptorSet) noexcept {
		VkCommandBufferBeginInfo info{};
		info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		info.pNext = nullptr;
		info.flags = 0;
		info.pInheritanceInfo = nullptr;

		assert(vkBeginCommandBuffer(this->cmdBuffer, &info) == VK_SUCCESS);

		VkMemoryBarrier memBarrier{};
		memBarrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
		memBarrier.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
		memBarrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;

		vkCmdBindPipeline(this->cmdBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, p_pipeline);
		vkCmdBindDescriptorSets(this->cmdBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, p_pipelineLayout, 0, 1, &p_descriptorSet, 0, nullptr);
		vkCmdDispatch(this->cmdBuffer, 1, 1, 1);
		vkCmdPipelineBarrier(this->cmdBuffer, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &memBarrier, 0, nullptr, 0, nullptr);

		vkEndCommandBuffer(this->cmdBuffer);
	}

	void Command::Submit(VkQueue p_queue) noexcept {
		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &this->cmdBuffer;

		vkQueueSubmit(p_queue, 1, &submitInfo, VK_NULL_HANDLE);
		vkQueueWaitIdle(p_queue);
	}

	void Command::createCmdPool(uint32_t p_queue_i) noexcept {
		VkCommandPoolCreateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		info.pNext = nullptr;
		info.flags = 0;
		info.queueFamilyIndex = p_queue_i;

		assert(vkCreateCommandPool(this->apiHandle, &info, nullptr, &this->cmdPool) == VK_SUCCESS);
	}

	void Command::allocCmdBuffer() noexcept {
		VkCommandBufferAllocateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		info.pNext = nullptr;
		info.commandPool = this->cmdPool;
		info.commandBufferCount = 1;
		info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

		assert(vkAllocateCommandBuffers(this->apiHandle, &info, &this->cmdBuffer) == VK_SUCCESS);
	}

}
