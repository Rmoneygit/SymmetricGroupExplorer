/*
    Author: Ryan Patrick
    Timestamp: 22-Dec-2026
    Purpose: Tests for the ordering defined for PermutationSet
 */

#include "Sym_data_types.hpp"
#include <gtest/gtest.h>

 // -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, ThreeCycleIsGreaterThanTransposition)
{
    const Sym::Permutation transposition{ 2, 1, 3 }; // Cycle notation: (1 2)
    const Sym::Permutation threeCycle{ 2, 3, 1 }; // Cycle notation: (1 2 3)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, threeCycle));
    EXPECT_FALSE(less(threeCycle, transposition));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, TwoTranspositions)
{
    const Sym::Permutation transposition1{ 2, 1, 3 }; // Cycle notation: (1 2)
    const Sym::Permutation transposition2{ 1, 3, 2 }; // Cycle notation: (2 3)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition1, transposition2));
    EXPECT_FALSE(less(transposition2, transposition1));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, DoubleSwapGreaterThanTransposition)
{
    const Sym::Permutation transposition{ 3, 2, 1, 4 }; // Cycle notation: (1 3)
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // Cycle notation: (1 2)(3 4)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, doubleSwap));
    EXPECT_FALSE(less(doubleSwap, transposition));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, TranspositionAndThreeCycleGreaterThanDoubleSwap)
{
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3, 5, 6 }; // Cycle notation: (1 2)(3 4)
    const Sym::Permutation transpositionAndThreeCycle{ 3, 2, 1, 5, 6, 4 }; // Cycle notation: (1 3)(4 5 6)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(doubleSwap, transpositionAndThreeCycle));
    EXPECT_FALSE(less(transpositionAndThreeCycle, doubleSwap));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, TwoTranspositionAndThreeCycles)
{
    const Sym::Permutation transpositionAndThreeCycle1{ 2, 1, 3, 5, 6, 4 }; // Cycle notation: (1 2)(4 5 6)
    const Sym::Permutation transpositionAndThreeCycle2{ 3, 2, 1, 5, 6, 4 }; // Cycle notation: (1 3)(4 5 6)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transpositionAndThreeCycle1, transpositionAndThreeCycle2));
    EXPECT_FALSE(less(transpositionAndThreeCycle2, transpositionAndThreeCycle1));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, CycleCountTakesPrecedenceOverLongestCycle)
{
    const Sym::Permutation threeCycle{ 2, 3, 1, 4, 5, 6, 7 }; // (1 2 3)
    const Sym::Permutation doubleSwap{ 1, 2, 3, 5, 4, 7, 6 }; // (4 5)(6 7)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(threeCycle, doubleSwap));
    EXPECT_FALSE(less(doubleSwap, threeCycle));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, LongestCycleTakesPrecedenceOverCycleNotation)
{
    const Sym::Permutation transposition{ 1, 2, 3, 5, 4 }; // (4 5)
    const Sym::Permutation threeCycle{ 2, 3, 1, 4, 5 }; // (1 2 3)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(transposition, threeCycle));
    EXPECT_FALSE(less(threeCycle, transposition));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, CycleNotationBreaksTieBetweenDoubleSwaps)
{
    const Sym::Permutation doubleSwap1{ 2, 1, 4, 3 }; // (1 2)(3 4)
    const Sym::Permutation doubleSwap2{ 3, 4, 1, 2 }; // (1 3)(2 4)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(doubleSwap1, doubleSwap2));
    EXPECT_FALSE(less(doubleSwap2, doubleSwap1));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, CycleNotationSortsTwoBeforeTen)
{
    const Sym::Permutation swapWithTen{ 10, 2, 3, 4, 5, 6, 7, 8, 9, 1 }; // (1 10)
    const Sym::Permutation swapWithTwo{ 2, 1, 3, 4, 5, 6, 7, 8, 9, 10 }; // (1 2)
    const Sym::PermutationLess less;

    // Compare cycle elements by their numeric values.
    EXPECT_TRUE(less(swapWithTwo, swapWithTen));
    EXPECT_FALSE(less(swapWithTen, swapWithTwo));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationLessTest, IdentityComesFirst)
{
    const Sym::Permutation identity{ 1, 2, 3 };
    const Sym::Permutation transposition{ 2, 1, 3 }; // (1 2)
    const Sym::PermutationLess less;

    EXPECT_TRUE(less(identity, transposition));
    EXPECT_FALSE(less(transposition, identity));
    EXPECT_FALSE(less(identity, identity));
}

// -------------------------------------------------------------------------------------------------
TEST(PermutationSetTest, IteratesInOrderAndRejectsDuplicates)
{
    const Sym::Permutation identity{ 1, 2, 3, 4 };
    const Sym::Permutation transposition1{ 2, 1, 3, 4 }; // (1 2)
    const Sym::Permutation transposition2{ 1, 3, 2, 4 }; // (2 3)
    const Sym::Permutation threeCycle{ 2, 3, 1, 4 }; // (1 2 3)
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // (1 2)(3 4)
    Sym::PermutationSet permutations{ doubleSwap, transposition2, threeCycle, identity, transposition1 };

    EXPECT_FALSE(permutations.insert(transposition1).second);

    const Sym::PermutationVector expected{ identity, transposition1, transposition2, threeCycle, doubleSwap };
    const Sym::PermutationVector actual(permutations.begin(), permutations.end());
    EXPECT_EQ(expected, actual);
}
