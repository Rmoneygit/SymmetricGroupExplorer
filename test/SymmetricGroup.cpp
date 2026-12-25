/*
    Author: Ryan Patrick
    Timestamp: 25-Dec-2026
    Purpose: Tests for routines for core algorithms dealing with the symmetric group.
 */

#include "Sym_symmetric_group.hpp"
#include <gtest/gtest.h>

 // -------------------------------------------------------------------------------------------------
TEST(CountDisjointCycles, DoubleSwap)
{
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // Cycle notation: (1 2)(3 4)
    const Sym::DisjointCycleCounts expectedCounts = { { 2, 2 } };

    const Sym::DisjointCycleCounts counts = Sym::CountDisjointCycles(doubleSwap);

    EXPECT_EQ(expectedCounts, counts);
}

// -------------------------------------------------------------------------------------------------
TEST(GetCycleNotationString, ThreeCycle)
{
    const Sym::Permutation permutation{ 2, 3, 1 };

    EXPECT_EQ("(1 2 3)", Sym::GetCycleNotationString(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetCycleNotationString, DoubleSwap)
{
    const Sym::Permutation permutation{ 2, 1, 4, 3 };

    EXPECT_EQ("(1 2)(3 4)", Sym::GetCycleNotationString(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetCycleNotationString, OrdersDisjointCyclesBySmallestElement)
{
    const Sym::Permutation permutation{ 2, 3, 1, 5, 8, 7, 6, 9, 4 };

    EXPECT_EQ("(1 2 3)(4 5 8 9)(6 7)", Sym::GetCycleNotationString(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetCycleNotationString, MultiDigitTranspositionOmitsFixedPoints)
{
    const Sym::Permutation permutation{ 10, 2, 3, 4, 5, 6, 7, 8, 9, 1 };

    EXPECT_EQ("(1 10)", Sym::GetCycleNotationString(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetCycleNotationString, Identity)
{
    const Sym::Permutation permutation{ 1, 2, 3, 4, 5 };

    EXPECT_EQ("(1)", Sym::GetCycleNotationString(permutation));
}
