// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_COMMAND_H)
#define JK_COMMAND_H

#include "Pipeline.h"

namespace JK {

	class Command {
	public:
		Command(JK::Application& p_app) noexcept;
		~Command() noexcept;

		void Record(VkPipeline p_pipeline, VkPipelineLayout p_pipelineLayout, VkDescriptorSet p_descriptorSet) noexcept;
		void Submit(VkQueue p_queue) noexcept;
	private:
		VkDevice apiHandle;
		VkCommandPool cmdPool;
		VkCommandBuffer cmdBuffer;

		void createCmdPool(uint32_t p_queue_i) noexcept;
		void allocCmdBuffer() noexcept;
	};

}

#endif // JK_COMMAND_H
