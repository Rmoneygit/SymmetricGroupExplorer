/*
    Author: Ryan Patrick
    Timestamp: 25-Dec-2026
    Purpose: Tests for routines for core algorithms dealing with the symmetric group.
 */

#include "Sym_symmetric_group.hpp"
#include <gtest/gtest.h>

#include <stdexcept>

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, Identity)
{
    const Sym::Permutation permutation{ 1, 2, 3, 4, 5 };

    EXPECT_TRUE(Sym::GetDisjointCycles(permutation).empty());
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, ThreeCycle)
{
    const Sym::Permutation permutation{ 3, 1, 2 };
    const Sym::DisjointCycles expected{ Sym::Cycle{ { 1, 3, 2 } } };

    EXPECT_EQ(expected, Sym::GetDisjointCycles(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, Transposition)
{
    const Sym::Permutation permutation{ 1, 4, 3, 2, 5 };
    const Sym::DisjointCycles expected{ Sym::Cycle{ { 2, 4 } } };

    EXPECT_EQ(expected, Sym::GetDisjointCycles(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, DoubleSwap)
{
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // Cycle notation: (1 2)(3 4)
    const Sym::DisjointCycles expected{ Sym::Cycle{ { 1, 2 } }, Sym::Cycle{ { 3, 4 } } };

    EXPECT_EQ(expected, Sym::GetDisjointCycles(doubleSwap));
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, TranspositionAndThreeCycle)
{
    const Sym::Permutation permutation{ 4, 5, 2, 1, 3 };
    const Sym::DisjointCycles expected{ Sym::Cycle{ { 1, 4 } }, Sym::Cycle{ { 2, 5, 3 } } };

    EXPECT_EQ(expected, Sym::GetDisjointCycles(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, FiveCycleThreeCycleAndSevenCycle)
{
    const Sym::Permutation permutation{ 4, 5, 6, 7, 8, 9, 10, 2, 12, 13, 14, 15, 1, 3, 11 };
    const Sym::DisjointCycles expected{
        Sym::Cycle{ { 1, 4, 7, 10, 13 } },
        Sym::Cycle{ { 2, 5, 8 } },
        Sym::Cycle{ { 3, 6, 9, 12, 15, 11, 14 } }
    };

    EXPECT_EQ(expected, Sym::GetDisjointCycles(permutation));
}

// -------------------------------------------------------------------------------------------------
TEST(GetDisjointCycles, RejectsInvalidPermutations)
{
    EXPECT_THROW(Sym::GetDisjointCycles({}), std::invalid_argument);
    EXPECT_THROW(Sym::GetDisjointCycles({ 0, 1 }), std::invalid_argument);
    EXPECT_THROW(Sym::GetDisjointCycles({ 1, 3 }), std::invalid_argument);
    EXPECT_THROW(Sym::GetDisjointCycles({ 2, 2 }), std::invalid_argument);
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
