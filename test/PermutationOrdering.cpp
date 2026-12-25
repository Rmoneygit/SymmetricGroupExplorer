/*
    Author: Ryan Patrick
    Timestamp: 22-Dec-2026
    Purpose: Tests for the ordering defined for PermutationSet
 */

#include "Sym_data_types.hpp"
#include <gtest/gtest.h>

TEST(PermutationLessTest, ThreeCycleIsGreaterThanTransposition)
{
    const Sym::Permutation threeCycle{ 2, 3, 1 }; // Cycle notation: (1 2 3)
    const Sym::Permutation transposition{ 2, 1, 3 }; // Cycle notation: (1 2)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, threeCycle));
}
