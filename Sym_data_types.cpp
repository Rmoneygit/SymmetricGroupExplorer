/*
    Author: Ryan Patrick
    Timestamp: 28-Nov-2026
    Purpose: Implementations of methods used by type declarations for the core code
 */

 // Normal includes
#include "Sym_data_types.hpp"
#include "Sym_symmetric_group.hpp"

// -------------------------------------------------------------------------------------------------
size_t sumCycleCount(Sym::DisjointCycleCounts cycleCounts)
{
    size_t sum;
    for (const auto& iter = cycleCounts.begin(); iter != cycleCounts.end(); ++iter)
    {
        sum = sum + iter->second;
    }

    return sum;
}

// -------------------------------------------------------------------------------------------------
bool Sym::PermutationLess::operator()(const Permutation& left, const Permutation& right)
{
    DisjointCycleCounts leftCycleCounts = CountDisjointCycles(left);
    DisjointCycleCounts rightCycleCounts = CountDisjointCycles(right);

    // If left has fewer disjoint cycles than right
    if (sumCycleCount(leftCycleCounts) < sumCycleCount(rightCycleCounts))
        return true;

    // The keys of std::map are sorted in ascending order
    const size_t longestCycleInLeft = leftCycleCounts.rbegin()->first;
    const size_t longestCycleInRight = rightCycleCounts.rbegin()->first;

    if (longestCycleInLeft < longestCycleInRight)
        return true;
}