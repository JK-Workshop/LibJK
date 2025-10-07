// Copyright (c) JK Workshop - All rights reserved

#include <vector>

#if !defined(JK_GRAPH_H)

#include "../Graph.h"

namespace JK {

#define graph Graph<NODE_S, EDGE_S, GraphImpl::ADJACENCY_ARRAY_LIST_COMPACT>
	
	template<size_t NODE_S, size_t EDGE_S>
	class graph {
	public:
		constexpr Graph() noexcept;
		constexpr ~Graph() noexcept;
	private:
		
	};

	constexpr Graph() noexcept
		: {

	}
	
#undef graph
	
}

#endif // JK_GRAPH_H