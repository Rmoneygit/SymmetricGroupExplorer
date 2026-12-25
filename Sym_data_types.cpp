/*
    Author: Ryan Patrick
    Timestamp: 28-Nov-2026
    Purpose: Implementations of methods used by type declarations for the core code
 */

 // Normal includes
#include "Sym_data_types.hpp"
#include "Sym_symmetric_group.hpp"

// -------------------------------------------------------------------------------------------------
size_t sumCycleCount(const Sym::DisjointCycleCounts& cycleCounts)
{
    size_t sum = 0;
    for (const auto& entry: cycleCounts)
    {
        sum = sum + entry.second;
    }

    return sum;
}

// -------------------------------------------------------------------------------------------------
bool Sym::PermutationLess::operator()(const Permutation& left, const Permutation& right) const
{
    DisjointCycleCounts leftCycleCounts = CountDisjointCycles(left);
    DisjointCycleCounts rightCycleCounts = CountDisjointCycles(right);

    const size_t leftCycleCount = sumCycleCount(leftCycleCounts);
    const size_t rightCycleCount = sumCycleCount(rightCycleCounts);

    // If left has fewer disjoint cycles than right
    if (leftCycleCount != rightCycleCount)
        return leftCycleCount < rightCycleCount;

    // The keys of std::map are sorted in ascending order. So the largest key,
    // and therefore the longest cycle, is at the end of the map. So use "reverse iterator"
    const size_t longestCycleInLeft = leftCycleCounts.empty() ? 0 : leftCycleCounts.rbegin()->first;
    const size_t longestCycleInRight = rightCycleCounts.empty() ? 0 : rightCycleCounts.rbegin()->first;

    if (longestCycleInLeft != longestCycleInRight)
        return longestCycleInLeft < longestCycleInRight;

    // Compare cycles in notation order, comparing their elements numerically.
    return GetDisjointCycles(left) < GetDisjointCycles(right);
}
