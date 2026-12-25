/*
    Author: Ryan Patrick
    Timestamp: Sep-29-2024
    Purpose: Declarations of routines for core algorithms dealing with the symmetric group.
 */

#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>

#include "Sym_data_types.hpp"

namespace Sym
{
    Permutation ComposePermutations(const Permutation& permutation1, const Permutation& permutation2);

    Permutation ComposePermutations(const PermutationPtrVector& permutations);

    void CommutePermutations(Permutation& permutation1, Permutation& permutation2);

    std::uint64_t CalculateOrder(const Permutation& permutation);

    bool EqualsIdentity(const Permutation& permutation);

    void SetToIdentity(Permutation& permutation);

    // Nontrivial cycles, each starting at its smallest element and ordered by that element.
    DisjointCycles GetDisjointCycles(const Permutation& permutation);

    std::string GetCycleNotationString(const Permutation& permutation);

    void ValidatePermutation(const Permutation& permutation);

    PermutationSet FindGeneratedSubgroup(const PermutationSet& subset);

    // Returns a map which, for instance, specifies that the permutation written in cycle notation 
    // has four 2-cycles, one 3-cycle, and nine 4-cycles. 1-cycles (unmoved elements) are not included
    // in the response
    DisjointCycleCounts CountDisjointCycles(const Permutation& permutation);
}
