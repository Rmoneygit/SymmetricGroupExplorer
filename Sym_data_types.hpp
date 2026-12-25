/*
    Author: Ryan Patrick
    Timestamp: 26-Jun-2025
    Purpose: Type declarations for the core code
 */

#pragma once

#include <compare>
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <vector>
#include <unordered_set>

namespace Sym
{
	using Permutation = std::vector<std::uint32_t>;
	using PermutationVector = std::vector<Permutation>;
	using PermutationPtrVector = std::vector<Permutation*>;

	struct Cycle
	{
		// Elements in traversal order, e.g. { 1, 3, 5 } represents (1 3 5).
		std::vector<std::uint32_t> elements;

		auto operator<=>(const Cycle&) const = default;
	};

	using DisjointCycles = std::vector<Cycle>;

	struct PermutationHash
	{
		std::size_t operator()(const Permutation& permutation) const noexcept
		{
			// This constant is (2^32)/phi, where phi is the golden ratio (sqrt(5) + 1)/2
			// It is commonly used in hashing due to having nice scattering properties
			constexpr std::size_t hashCombineConstant = 0x9e3779b9;
			std::size_t seed = permutation.size();

			for (const std::uint32_t value : permutation)
			{
				// Bitwise XOR assignment operator ^=. Seed << 6 moves bits upward, while
				// seed >> 2 moves bits downward. The addition and XOR help spread changes
				// across the result. The empty braces {} initialize the hash, and (value) calls
				// its operator() implementation to produce the hash.
				seed ^= std::hash<std::uint32_t>{}(value)
					+ hashCombineConstant
					+ (seed << 6)
					+ (seed >> 2);
			}

			return seed;
		}
	};

	using PermutationUnorderedSet = std::unordered_set<Permutation, PermutationHash>;

	// Represents [cycle length] ---> [number of cycles of length n]
	// 
	// Example:
	// 2 --> 4
	// 3 --> 1
	// 4 --> 9
	// 
	// This means the permutation has four 2-cycles, one 3-cycle, and nine 4-cycles
	using DisjointCycleCounts = std::map<std::size_t, std::size_t>;

	struct PermutationLess
	{
		bool operator()(const Permutation& left, const Permutation& right) const;
	};

	using PermutationSet = std::set<Permutation, PermutationLess>;
}
