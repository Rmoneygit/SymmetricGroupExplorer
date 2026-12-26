/*
    Author: Ryan Patrick
    Timestamp: 28-Nov-2026
    Purpose: Implementations of methods used by type declarations for the core code
 */

 // Normal includes
#include "Sym_data_types.hpp"
#include "Sym_symmetric_group.hpp"

// -------------------------------------------------------------------------------------------------
static std::size_t longestCycleLength(const Sym::DisjointCycles& cycles)
{
    std::size_t longest = 0;
    for (const Sym::Cycle& cycle : cycles)
    {
        if (cycle.elements.size() > longest)
            longest = cycle.elements.size();
    }

    return longest;
}

// -------------------------------------------------------------------------------------------------
bool Sym::PermutationLess::operator()(const Permutation& left, const Permutation& right) const
{
    const DisjointCycles leftCycles = GetDisjointCycles(left);
    const DisjointCycles rightCycles = GetDisjointCycles(right);

    if (leftCycles.size() != rightCycles.size())
        return leftCycles.size() < rightCycles.size();

    const std::size_t longestCycleInLeft = longestCycleLength(leftCycles);
    const std::size_t longestCycleInRight = longestCycleLength(rightCycles);

    if (longestCycleInLeft != longestCycleInRight)
        return longestCycleInLeft < longestCycleInRight;

    // Compare cycle elements numerically in canonical notation order.
    return leftCycles < rightCycles;
}
