// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_PIPELINE_H)
#define JK_PIPELINE_H

#include "Application.h"

namespace JK {

	class Pipeline final {
	public:
		Pipeline(VkDevice p_apiHandle, VkShaderModule p_shaderModule) noexcept;
		~Pipeline() noexcept;

		VkDescriptorSetLayout DescriptorSetLayout;
		VkDescriptorSet DescriptorSet;
		VkDescriptorPool DescriptorPool;
		VkPipelineLayout PipelineLayout;
		VkPipeline ComputePipeline;

		void UpdateDescriptorSet(VkBuffer* p_buffers) noexcept;
	private:
		VkDevice apiHandle;

		void createDescriptorLayout() noexcept;
		void createPipelineLayout() noexcept;
		void createPipeline(VkShaderModule p_shaderModule) noexcept;
		void createDescriptorPool() noexcept;
		void allocDescriptorSets() noexcept;
	};

}

#endif // JK_PIPELINE_H
