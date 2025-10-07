// Copyright (C) JK Workshop - All rights reserved

#if !defined(JK_GRAPH_H)
#define JK_GRAPH_H

#include "CompileTime.h"

namespace JK {

	enum class GraphImpl : uint32_t {
		ADJACENCY_ARRAY_LIST_COMPACT,
		ADJACENCY_ARRAY_LIST_LOOSE,
		ADJACENCY_LINKED_LIST,
		ADJACENCY_MATRIX
	};

	template<GraphImpl IMPLEMENTATION, >
	struct GraphConstructInfo {
		constexpr static GraphImpl Implementation = IMPLEMENTATION;
	};

	template<size_t NODE_S, size_t EDGE_S, GraphImpl IMPLEMENTATION>
	class Graph {};
}

#endif // JK_GRAPH_H
