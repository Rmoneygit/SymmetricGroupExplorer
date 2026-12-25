/*
    Author: Ryan Patrick
    Timestamp: 22-Dec-2026
    Purpose: Tests for the ordering defined for PermutationSet
 */

#include "Sym_data_types.hpp"
#include <gtest/gtest.h>

TEST(PermutationLessTest, ThreeCycleIsGreaterThanTransposition)
{
    const Sym::Permutation transposition{ 2, 1, 3 }; // Cycle notation: (1 2)
    const Sym::Permutation threeCycle{ 2, 3, 1 }; // Cycle notation: (1 2 3)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, threeCycle));
}

TEST(PermutationLessTest, TwoTranspositions)
{
    const Sym::Permutation transposition1{ 2, 1, 3 }; // Cycle notation: (1 2)
    const Sym::Permutation transposition2{ 1, 3, 2 }; // Cycle notation: (2 3)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition1, transposition2));
}

TEST(PermutationLessTest, DoubleSwapGreaterThanTransposition)
{
    const Sym::Permutation transposition{ 3, 2, 1, 4 }; // Cycle notation: (1 3)
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // Cycle notation: (1 2)(3 4)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, doubleSwap));
}